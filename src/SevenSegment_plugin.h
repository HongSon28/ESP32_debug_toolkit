#pragma once
#include <Arduino.h>
// Bare two-digit display, classic ESP32-WROOM. No driver IC.
// A B C D E F G -> 12 13 14 15 16 17 18 respectively, each via 1 kOhm.
// D1 (left) -> 21, D2 (right) -> 22, DP unconnected. Direct drive only.
// Use 3.3 V logic. Higher resistor values limit the combined digit current.
// Do NOT call Wire.begin(): 21/22 are digit outputs. Disconnect I2C devices.
// GPIO12 and 15 are boot straps. If boot fails move A,D to 25,26 and
// edit pins below. Do not use pins reserved by PSRAM on WROVER boards.
// Expect 18 at startup, then 88, then a repeating 00-99 count.
namespace seven_segment {
constexpr bool commonAnode = false; // true for direct common-anode wiring
constexpr uint8_t pins[] = {12,13,14,15,16,17,18};
constexpr uint8_t digits[] = {21,22};
constexpr uint8_t masks[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
// Common cathode: segment anodes driven HIGH to light, digit cathode pulled LOW.
// Common anode: everything inverted.
constexpr int segOn    = commonAnode ? LOW  : HIGH;
constexpr int segOff   = commonAnode ? HIGH : LOW;
constexpr int digitOn  = commonAnode ? HIGH : LOW;
constexpr int digitOff = commonAnode ? LOW  : HIGH;
unsigned long start;
void show(int side, int number) {
  digitalWrite(digits[0], digitOff);
  digitalWrite(digits[1], digitOff);
  for (int i=0; i<7; ++i)
    digitalWrite(pins[i], (masks[number] & (1 << i)) ? segOn : segOff);
  digitalWrite(digits[side], digitOn);
  delayMicroseconds(2000);
  digitalWrite(digits[side], digitOff);
}
}
void setup_device() {
  using namespace seven_segment;
  for (auto p : digits) { pinMode(p,OUTPUT); digitalWrite(p,digitOff); }
  for (auto p : pins) { pinMode(p,OUTPUT); digitalWrite(p,segOff); }
  Serial.println("Display test: 18, 88, then 00-99");
  start = millis();
}
void loop_device() {
  using namespace seven_segment;
  unsigned long t = millis() - start;
  int value = t < 2000 ? 18 : t < 4000 ? 88 : ((t-4000)/500)%100;
  show(0,value/10);
  show(1,value%10);
  delay(1);
}
