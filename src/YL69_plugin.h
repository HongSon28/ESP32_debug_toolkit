#pragma once
/* YL-69 resistive soil moisture probe + comparator module (ESP32).
   Module VCC -> 3.3V, GND -> GND, AO -> GPIO35; DO unused.
   Only use 3.3V supply if your board operates correctly at 3.3V.
   Readings depend on soil and board; calibrate air/dry and wet separately.
   HIGHER reading = DRIER (probe resistance rises as soil dries).
   Expect near 4095 in air and a clearly lower value in wet soil or water.
   Power probe only during measurements in long-term projects to limit corrosion.
   Dependencies: ESP32 Arduino core only.
*/
#include <Arduino.h>
const int YL69_PIN = 35;
void setup_device() {
  analogReadResolution(12);
  analogSetPinAttenuation(YL69_PIN, ADC_11db);
  Serial.println("YL-69 ready; compare dry vs wet readings");
  Serial.println("Higher reading = drier, lower reading = wetter.");
}
void loop_device() {
  int raw = analogRead(YL69_PIN);
  Serial.printf("YL-69 raw: %d / 4095 (higher = drier, calibration required)",raw);
  if (raw <= 5)
    Serial.print("  Near 0: probe shorted or AO wiring fault");
  Serial.println();
  delay(1000);
}
