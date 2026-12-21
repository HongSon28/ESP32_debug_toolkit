#pragma once
/***************************************************************************
* Test sketch for the MAX30102 heart rate & SpO2 sensor (ESP32)
*
* Call setup_max30102() once in setup() and loop_max30102() in loop().
*
* What it tests:
*   1. I2C connection (part ID must be 0x15)
*   2. On-chip temperature sensor
*   3. Finger detection from the IR reading
*   4. Heart rate (bpm) and SpO2 (%) once per second, after 4 s of data
*
* Library (Arduino IDE -> Library Manager):
*   - SparkFun MAX3010x Pulse and Proximity Sensor Library
*
* Wiring (ESP32 DevKit):
*   MAX30102     ESP32
*   VIN          3V3
*   GND          GND
*   SDA          GPIO 21
*   SCL          GPIO 22
*   INT          not needed
*
* To use different pins, #define them BEFORE including this file, e.g.
*   #define MAX_SDA 16
*   #define MAX_SCL 17
*   #include "max30102_test.h"
*
* NOTE: This is a hobby sensor, not a medical device.
***************************************************************************/

#include <Arduino.h>
#include <Wire.h>
#include "MAX30105.h"          // works for MAX30102 too
#include "spo2_algorithm.h"

/* ----------------------------- Pins ------------------------------------- */
#ifndef MAX_SDA
  #define MAX_SDA 21
#endif
#ifndef MAX_SCL
  #define MAX_SCL 22
#endif

/* --------------------------- Settings ----------------------------------- */
#ifndef MAX_LED_BRIGHTNESS
  #define MAX_LED_BRIGHTNESS 60   // 0 = off, 255 = 50 mA. Lower if readings max out
#endif
#ifndef MAX_FINGER_THRESHOLD
  #define MAX_FINGER_THRESHOLD 50000   // IR below this = no finger
#endif

#define MAX_BUFFER_LEN 100        // 100 samples = 4 s at 25 samples/s
#define MAX_STEP        25        // recalculate every 25 new samples (1 s)

MAX30105 maxSensor;

static bool     maxOK = false;
static uint32_t irBuffer[MAX_BUFFER_LEN];
static uint32_t redBuffer[MAX_BUFFER_LEN];
static uint8_t  bufIndex = 0;

/* ----------------------------- API -------------------------------------- */
void setup_max30102() {
  static bool wireStarted = false;
  if (!wireStarted) {                            // also called again on retry
    Wire.begin(MAX_SDA, MAX_SCL);
    wireStarted = true;
  }

  if (!maxSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 does not respond");
    Serial.println("  Check VIN, GND, SDA, SCL wiring and the pin numbers.");
    Serial.println("  Retrying in 2 seconds.");
    return;
  }
  maxOK = true;
  Serial.println("MAX30102 is connected");

  Serial.print("Part ID: 0x");
  Serial.println(maxSensor.readPartID(), HEX);   // should be 0x15

  /*  setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange)
   *  ledMode 2 = Red + IR (needed for SpO2)
   *  sampleRate 100 / sampleAverage 4 = 25 samples per second
   */
  maxSensor.setup(MAX_LED_BRIGHTNESS, 4, 2, 100, 411, 4096);

  maxSensor.enableDIETEMPRDY();                  // needed for readTemperature()
  Serial.print("Temperature in °C: ");
  Serial.println(maxSensor.readTemperature());

  Serial.println("Place your finger on the sensor and keep still...");
}

void loop_max30102() {
  if (!maxOK) {
    delay(2000);
    setup_max30102();
    return;
  }

  maxSensor.check();                             // pull new samples from the sensor
  while (maxSensor.available()) {
    redBuffer[bufIndex] = maxSensor.getFIFORed();
    irBuffer[bufIndex]  = maxSensor.getFIFOIR();
    maxSensor.nextSample();
    bufIndex++;

    if (bufIndex < MAX_BUFFER_LEN) continue;     // wait until the buffer is full

    /* ---- Buffer full: calculate and print ---- */
    uint32_t ir  = irBuffer[MAX_BUFFER_LEN - 1];
    uint32_t red = redBuffer[MAX_BUFFER_LEN - 1];

    Serial.print("IR: ");
    Serial.print(ir);
    Serial.print("   Red: ");
    Serial.print(red);

    if (ir < MAX_FINGER_THRESHOLD) {
      Serial.println("   No finger detected");
    } else {
      int32_t spo2, heartRate;
      int8_t  validSpo2, validHeartRate;
      maxim_heart_rate_and_oxygen_saturation(irBuffer, MAX_BUFFER_LEN, redBuffer,
                                             &spo2, &validSpo2,
                                             &heartRate, &validHeartRate);

      Serial.print("   HR: ");
      if (validHeartRate) { Serial.print(heartRate); Serial.print(" bpm"); }
      else                { Serial.print("--"); }

      Serial.print("   SpO2: ");
      if (validSpo2) { Serial.print(spo2); Serial.println(" %"); }
      else           { Serial.println("--"); }
    }

    /* Keep the newest 75 samples, collect 25 new ones (1 s) before the next result */
    for (uint8_t i = MAX_STEP; i < MAX_BUFFER_LEN; i++) {
      redBuffer[i - MAX_STEP] = redBuffer[i];
      irBuffer[i - MAX_STEP]  = irBuffer[i];
    }
    bufIndex = MAX_BUFFER_LEN - MAX_STEP;
  }
}
