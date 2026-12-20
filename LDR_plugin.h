#pragma once
#include <Arduino.h>
// Classic ESP32 GL55 wiring: 3V3 -- LDR -- GPIO34 -- 10 kOhm -- GND.
// Alternatively connect a 3.3 V LM393 module's AO to GPIO34, with shared
// ground. Do not use DO or 5 V. Module output direction may be reversed.
// Cover and uncover the LDR. The divider above reads higher in bright light.
// Values are raw ADC counts, not lux. No additional library required.
void setup_device() {
  pinMode(34, INPUT);
  analogReadResolution(12);
  Serial.println("LDR on GPIO34: cover and uncover the sensor.");
}
void loop_device() {
  unsigned sum = 0;
  for (int i=0; i<16; ++i) {
    sum += analogRead(34);
    delay(1);
  }
  unsigned raw = sum/16;
  Serial.printf("LDR: %u / 4095",raw);
  if (raw <= 5 || raw >= 4090)
    Serial.print("  Near ADC limit. Change light level and check wiring.");
  Serial.println();
  delay(250);
}
