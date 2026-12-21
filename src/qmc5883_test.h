#pragma once
/***************************************************************************
* Test sketch for the QMC5883L 3-axis magnetometer / compass (ESP32)
* (sold as GY-271, often labelled "HMC5883L")
*
* Call setup_qmc5883() once in setup() and loop_qmc5883() in loop().
*
* What it tests:
*   1. I2C scan - tells you which chip is actually on your board
*   2. X, Y, Z magnetic field (raw and in microtesla)
*   3. Heading (0-359°) and direction (N, NNE, NE ...)
*   4. Optional calibration (set QMC_CALIBRATE to 1)
*
* Library (Arduino IDE -> Library Manager):
*   - QMC5883LCompass by MPrograms
*
* Wiring (ESP32 DevKit):
*   QMC5883      ESP32
*   VCC          3V3
*   GND          GND
*   SDA          GPIO 21
*   SCL          GPIO 22
*   DRDY         not needed
*
* To use different pins, #define them BEFORE including this file, e.g.
*   #define QMC_SDA 16
*   #define QMC_SCL 17
*   #include "qmc5883_test.h"
***************************************************************************/

#include <Arduino.h>
#include <Wire.h>
#include <QMC5883LCompass.h>

/* ----------------------------- Pins ------------------------------------- */
#ifndef QMC_SDA
  #define QMC_SDA 21
#endif
#ifndef QMC_SCL
  #define QMC_SCL 22
#endif

/* --------------------------- Settings ----------------------------------- */
#ifndef QMC_CALIBRATE
  #define QMC_CALIBRATE 0       // 1 = run calibration at startup (rotate sensor ~10 s)
#endif
#ifndef QMC_INTERVAL_MS
  #define QMC_INTERVAL_MS 500   // print every 0.5 s
#endif

#define QMC5883L_ADDR 0x0D
#define HMC5883L_ADDR 0x1E
#define QMC5883P_ADDR 0x2C

QMC5883LCompass compass;

static bool          qmcOK = false;
static unsigned long qmcLast = 0;

/* --------------------------- Helpers ------------------------------------ */
static bool i2cFound(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

/* Default range is ±8 G -> 3000 counts per gauss. 1 gauss = 100 µT */
static float countsToMicroTesla(int counts) {
  return counts / 30.0;
}

/* ----------------------------- API -------------------------------------- */
void setup_qmc5883() {
  static bool wireStarted = false;
  if (!wireStarted) {                    // also called again on retry
    Wire.begin(QMC_SDA, QMC_SCL);
    wireStarted = true;
  }

  Serial.println("Scanning I2C...");
  if (i2cFound(QMC5883L_ADDR)) {
    Serial.println("QMC5883L found at 0x0D");
    qmcOK = true;
  } else if (i2cFound(HMC5883L_ADDR)) {
    Serial.println("Found HMC5883L at 0x1E - this is a different chip.");
    Serial.println("  Use an HMC5883L library instead of QMC5883LCompass.");
  } else if (i2cFound(QMC5883P_ADDR)) {
    Serial.println("Found QMC5883P at 0x2C - this is a different chip.");
    Serial.println("  Use a QMC5883P library instead of QMC5883LCompass.");
  } else {
    Serial.println("QMC5883 does not respond");
    Serial.println("  Check VCC, GND, SDA, SCL wiring and the pin numbers.");
  }
  if (!qmcOK) {
    Serial.println("  Retrying in 2 seconds.");
    return;
  }

  compass.init();

#if QMC_CALIBRATE
  Serial.println("Calibrating: rotate the sensor slowly in all directions...");
  delay(2000);
  compass.calibrate();
  Serial.println("Done! Copy these lines into your code:");
  Serial.print("compass.setCalibrationOffsets(");
  Serial.print(compass.getCalibrationOffset(0)); Serial.print(", ");
  Serial.print(compass.getCalibrationOffset(1)); Serial.print(", ");
  Serial.print(compass.getCalibrationOffset(2)); Serial.println(");");
  Serial.print("compass.setCalibrationScales(");
  Serial.print(compass.getCalibrationScale(0)); Serial.print(", ");
  Serial.print(compass.getCalibrationScale(1)); Serial.print(", ");
  Serial.print(compass.getCalibrationScale(2)); Serial.println(");");
#endif

  /* If you already have calibration values, put them here: */
  // compass.setCalibrationOffsets(0.00, 0.00, 0.00);
  // compass.setCalibrationScales(1.00, 1.00, 1.00);

  Serial.println("Keep the sensor flat and away from magnets, motors and speakers.");
}

void loop_qmc5883() {
  if (!qmcOK) {
    delay(2000);
    setup_qmc5883();
    return;
  }
  if (millis() - qmcLast < QMC_INTERVAL_MS) return;
  qmcLast = millis();

  compass.read();
  int x = compass.getX();
  int y = compass.getY();
  int z = compass.getZ();
  int azimuth = compass.getAzimuth();          // -180..180
  if (azimuth < 0) azimuth += 360;             //  0..359

  char dir[4];
  compass.getDirection(dir, azimuth);
  dir[3] = '\0';

  Serial.println("Magnetic field raw (x,y,z):");
  Serial.print(x); Serial.print("   ");
  Serial.print(y); Serial.print("   ");
  Serial.println(z);

  Serial.println("Magnetic field in uT (x,y,z):");
  Serial.print(countsToMicroTesla(x)); Serial.print("   ");
  Serial.print(countsToMicroTesla(y)); Serial.print("   ");
  Serial.println(countsToMicroTesla(z));

  Serial.print("Heading: ");
  Serial.print(azimuth);
  Serial.print("°   Direction: ");
  Serial.println(dir);

  Serial.println("********************************************");
}
