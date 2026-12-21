#pragma once
/* KY-002 vibration switch (ESP32).
   Typical 3-pin module: + -> 3.3V, - -> GND, S -> GPIO27.
   This is a mechanical vibration SWITCH, not an acceleration sensor.
   Some variants have opposite polarity; verify by tapping the module.
   Contact closures can be shorter than a millisecond and bounce, so edges
   are counted by interrupt and reported as one line per 200 ms window.
   Dependencies: ESP32 Arduino core only.
*/
#include <Arduino.h>
const int KY002_PIN = 27;
const unsigned long KY002_REPORT_MS = 200;
volatile uint32_t ky002_edges = 0;
unsigned long ky002_last_report = 0;
uint32_t ky002_total_events = 0;

void IRAM_ATTR ky002_isr() {
  ky002_edges++;
}

void setup_device() {
  pinMode(KY002_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(KY002_PIN), ky002_isr, CHANGE);
  Serial.printf("KY-002 ready on GPIO%d, resting level %s\n", KY002_PIN,
                digitalRead(KY002_PIN) == LOW ? "LOW" : "HIGH");
  Serial.println("Tap the module: each tap should print a vibration event.");
}

void loop_device() {
  if (millis() - ky002_last_report < KY002_REPORT_MS) return;
  ky002_last_report = millis();

  noInterrupts();
  uint32_t edges = ky002_edges;
  ky002_edges = 0;
  interrupts();

  if (edges > 0) {
    ky002_total_events++;
    Serial.printf("Vibration event #%lu: %lu edges, pin now %s\n",
                  (unsigned long)ky002_total_events, (unsigned long)edges,
                  digitalRead(KY002_PIN) == LOW ? "LOW" : "HIGH");
  }
}
