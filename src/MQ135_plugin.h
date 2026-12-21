#pragma once
/* MQ135 air-quality trend test (ESP32).
   Wiring: module VCC -> 5V (if required by your module), GND -> GND,
   AO -> voltage divider -> GPIO34. Example divider: AO--10k--GPIO34--20k--GND.
   The divider scales AO by 20/(10+20), so module AO = pin voltage x 1.5.
   The ESP32 ADC reads accurately only up to about 3.1 V, so AO above about
   4.6 V saturates. Set MQ135_DIVIDER to 1.0 if AO is wired directly (3.3 V module).
   DO is unused. Allow sensor to warm up; readings are NOT calibrated ppm/AQI.
   Never connect 5V AO/DO directly to ESP32 pins.
   Dependencies: ESP32 Arduino core only.
*/

#include <Arduino.h>

const int MQ135_PIN = 34;
const float MQ135_DIVIDER = 1.5f;     // (10k + 20k) / 20k
const int MQ135_PIN_MAX_MV = 3100;    // ESP32 ADC usable limit at 11 dB

void setup_device() {
  analogReadResolution(12);
  analogSetPinAttenuation(MQ135_PIN, ADC_11db);

  Serial.println("MQ135 Gas Sensor Ready!");
  Serial.println("Let the heater warm up, then watch the AO voltage trend.");
}

void loop_device() {
  int raw = analogRead(MQ135_PIN);
  int mv = analogReadMilliVolts(MQ135_PIN);
  int aoMv = (int)(mv * MQ135_DIVIDER + 0.5f);

  Serial.printf("MQ135 ADC: %d / 4095 | pin: %d mV | module AO: ~%d mV", raw, mv, aoMv);
  if (raw >= 4090 || mv >= MQ135_PIN_MAX_MV)
    Serial.print("  SATURATED: above ADC range, reading is not reliable");
  else if (raw <= 5)
    Serial.print("  Near 0: check AO wiring and module power");
  Serial.println();

  delay(1000);
}
