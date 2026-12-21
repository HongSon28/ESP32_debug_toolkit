
#pragma once

/*
 * WS2812 / NeoPixel 4x4 Matrix (16 LEDs), ESP32
 *
 * Wiring:
 * DIN -> GPIO18 via 330-470 ohm resistor
 * GND -> ESP32 GND and PSU GND
 * 5V  -> Regulated 5V supply (up to ~1A full white)
 *
 * Add ~1000uF capacitor across 5V/GND near matrix.
 * Use 3.3V-to-5V logic level shifter (74AHCT125 recommended).
 * Do NOT power the matrix from ESP32 GPIO.
 *
 * Dependencies: Adafruit NeoPixel (Arduino Library Manager)
 *
 * Available API:
 * setPixel(index, red, green, blue)
 * setPixelXY(x, y, red, green, blue)
 * setAll(red, green, blue)
 * setPattern(pattern)
 * clearMatrix()
 * showMatrix()
 *
 * LED index: 0-15
 * RGB values: 0-255
 */

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

const int WS2812_PIN = 18;
const int WS2812_COUNT = 16;

Adafruit_NeoPixel pixels(
  WS2812_COUNT,
  WS2812_PIN,
  NEO_GRB + NEO_KHZ800
);

// Store RGB colours for all 16 LEDs (filled by the test pattern)
uint8_t ledColors[16][3] = {};

// Set colour of one LED (index 0-15)
void setPixel(int index, uint8_t r, uint8_t g, uint8_t b) {
  if (index < 0 || index >= WS2812_COUNT) return;

  ledColors[index][0] = r;
  ledColors[index][1] = g;
  ledColors[index][2] = b;
}

// Matrix wiring order. To check yours, light LED 3 and LED 4 with setPixel():
// if LED 4 sits directly below LED 3 it is serpentine, if it is at the far
// left of the second row it is progressive.
// true  = serpentine (row 1 runs right-to-left, row 2 left-to-right, ...)
// false = progressive (every row runs left-to-right)
const bool WS2812_SERPENTINE = false;

// Set LED using x,y coordinates (0-3), row-major
void setPixelXY(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
  if (x < 0 || x >= 4 || y < 0 || y >= 4) return;

  int index = (WS2812_SERPENTINE && y % 2 == 1) ? y * 4 + (3 - x)
                                                 : y * 4 + x;

  setPixel(index, r, g, b);
}

// Set all LEDs to the same colour
void setAll(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < WS2812_COUNT; i++) {
    setPixel(i, r, g, b);
  }
}

// Load a complete 16-LED RGB pattern
void setPattern(const uint8_t pattern[16][3]) {
  for (int i = 0; i < WS2812_COUNT; i++) {
    setPixel(i,
             pattern[i][0],
             pattern[i][1],
             pattern[i][2]);
  }
}

// Turn off all LEDs
void clearMatrix() {
  setAll(0, 0, 0);
}

// Update the physical LED matrix
void showMatrix() {
  for (int i = 0; i < WS2812_COUNT; i++) {
    pixels.setPixelColor(
      i,
      pixels.Color(
        ledColors[i][0],
        ledColors[i][1],
        ledColors[i][2]
      )
    );
  }

  pixels.show();
}

// Test colours: each LED steps through all of them, so every channel
// (R, G, B) of every LED is checked, plus white for all channels together.
const uint8_t ws2812TestColors[4][3] = {
  {255, 0, 0},     // red
  {0, 255, 0},     // green
  {0, 0, 255},     // blue
  {255, 255, 255}  // white
};
const char* const ws2812TestNames[4] = {"red", "green", "blue", "white"};
uint8_t ws2812Phase = 0;
unsigned long ws2812LastStep = 0;

// Shift the pattern: LED i shows colour (i + phase) % 4
void ws2812ApplyPhase() {
  for (int i = 0; i < WS2812_COUNT; i++) {
    const uint8_t* c = ws2812TestColors[(i + ws2812Phase) % 4];
    setPixel(i, c[0], c[1], c[2]);
  }
  showMatrix();
  Serial.printf("Step %u: LED 0 is %s (pattern red, green, blue, white repeating)\n",
                ws2812Phase, ws2812TestNames[ws2812Phase]);
}

// Initialize the WS2812 matrix
void setup_device() {
  pixels.begin();
  pixels.setBrightness(35);

  Serial.println("WS2812 4x4 Matrix ready");
  Serial.println("Every LED steps through red, green, blue and white, 1 s each.");
  Serial.println("An LED that stays dark or shows the wrong colour in any step is faulty.");
  ws2812Phase = 0;
  ws2812ApplyPhase();
  ws2812LastStep = millis();
}

// Main loop: shift the colour pattern once per second
void loop_device() {
  if (millis() - ws2812LastStep >= 1000) {
    ws2812LastStep = millis();
    ws2812Phase = (ws2812Phase + 1) % 4;
    ws2812ApplyPhase();
  }
  delay(10);
}
