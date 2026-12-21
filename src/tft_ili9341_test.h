#pragma once
/***************************************************************************
* Test sketch for the 2.8" ILI9341 240x320 SPI TFT display (ESP32)
*
* Call setup_display() once in setup() and loop_display() in loop().
*
* What it tests:
*   1. Register read-back over SPI (Serial Monitor, 115200 baud)
*   2. Full-screen colour fills (red, green, blue, white, black)
*   3. Text, lines, rectangles and circles
*   4. All 4 rotations
*   5. A live counter that updates every second
*
* Libraries (Arduino IDE -> Library Manager):
*   - Adafruit ILI9341
*   - Adafruit GFX Library (installed automatically as a dependency)
*
* Wiring (ESP32 DevKit):
*   TFT pin      ESP32
*   VCC          3V3 (or 5V/VIN if jumper J1 on the back is open)
*   GND          GND
*   CS           GPIO 5
*   RESET        GPIO 33
*   DC / RS      GPIO 27
*   SDI (MOSI)   GPIO 23
*   SCK          GPIO 18
*   LED          GPIO 32  (or connect directly to 3V3)
*   SDO (MISO)   GPIO 19  (optional, only for the register read-back)
*   T_* / SD_*   not connected
*
* To use different pins, #define them BEFORE including this file, e.g.
*   #define TFT_DC 4
*   #include "tft_ili9341_test.h"
* Avoid GPIO 0, 2, 12, 15 (boot pins) and 6-11 (flash).
***************************************************************************/

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

/* ----------------------------- Pins ------------------------------------- */
#ifndef TFT_SCK
  #define TFT_SCK   18
#endif
#ifndef TFT_MOSI
  #define TFT_MOSI  23
#endif
#ifndef TFT_MISO
  #define TFT_MISO  19
#endif
#ifndef TFT_CS
  #define TFT_CS     5
#endif
#ifndef TFT_DC
  #define TFT_DC    27
#endif
#ifndef TFT_RST
  #define TFT_RST   33      // -1 if RESET is tied to 3V3
#endif
#ifndef TFT_LED
  #define TFT_LED   32      // -1 if LED is tied to 3V3
#endif

/* --------------------------- Settings ----------------------------------- */
#ifndef TFT_SPI_HZ
  #define TFT_SPI_HZ 27000000UL   // lower to 20000000UL if the image is garbled
#endif
#ifndef TFT_ROTATION
  #define TFT_ROTATION 1          // 0/2 = portrait 240x320, 1/3 = landscape 320x240
#endif

Adafruit_ILI9341 tft = Adafruit_ILI9341(&SPI, TFT_DC, TFT_CS, TFT_RST);

static unsigned long lastUpdate = 0;
static unsigned long counter    = 0;

/* --------------------------- Helpers ------------------------------------ */
static bool readRegisters() {
  uint8_t mode   = tft.readcommand8(ILI9341_RDMODE);
  uint8_t madctl = tft.readcommand8(ILI9341_RDMADCTL);
  uint8_t pixfmt = tft.readcommand8(ILI9341_RDPIXFMT);
  uint8_t diag   = tft.readcommand8(ILI9341_RDSELFDIAG);

  Serial.print("  Power mode : 0x"); Serial.println(mode, HEX);
  Serial.print("  MADCTL     : 0x"); Serial.println(madctl, HEX);
  Serial.print("  Pixel fmt  : 0x"); Serial.println(pixfmt, HEX);
  Serial.print("  Self diag  : 0x"); Serial.println(diag, HEX);

  return pixfmt == 0x05;   // 0x05 = 16-bit colour, set by tft.begin()
}

static void colourTest() {
  Serial.println("Colour test...");
  const uint16_t colours[] = { ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE,
                               ILI9341_WHITE, ILI9341_BLACK };
  for (uint8_t i = 0; i < 5; i++) {
    tft.fillScreen(colours[i]);
    delay(400);
  }
}

static void shapeTest() {
  Serial.println("Shape test...");
  int16_t w = tft.width();
  int16_t h = tft.height();

  tft.fillScreen(ILI9341_BLACK);
  tft.drawRect(0, 0, w, h, ILI9341_WHITE);               // screen edge
  tft.drawLine(0, 0, w - 1, h - 1, ILI9341_RED);          // diagonals
  tft.drawLine(w - 1, 0, 0, h - 1, ILI9341_GREEN);
  tft.fillRect(20, 20, 60, 40, ILI9341_BLUE);
  tft.fillCircle(w - 60, 50, 30, ILI9341_YELLOW);
  tft.drawCircle(w / 2, h / 2, 50, ILI9341_CYAN);
  tft.fillTriangle(30, h - 20, 80, h - 80, 130, h - 20, ILI9341_MAGENTA);
  delay(1500);
}

static void rotationTest() {
  Serial.println("Rotation test...");
  for (uint8_t r = 0; r < 4; r++) {
    tft.setRotation(r);
    tft.fillScreen(ILI9341_BLACK);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(3);
    tft.setCursor(10, 10);
    tft.print("Rotation ");
    tft.print(r);
    tft.setTextSize(2);
    tft.setCursor(10, 50);
    tft.print(tft.width());
    tft.print(" x ");
    tft.print(tft.height());
    delay(800);
  }
  tft.setRotation(TFT_ROTATION);
}

static void drawMainScreen(bool ok) {
  tft.fillScreen(ILI9341_BLACK);

  tft.fillRect(0, 0, tft.width(), 32, ILI9341_NAVY);
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE, ILI9341_NAVY);
  tft.setCursor(8, 9);
  tft.print("ILI9341 TEST");

  tft.setTextColor(ok ? ILI9341_GREEN : ILI9341_YELLOW, ILI9341_BLACK);
  tft.setCursor(8, 50);
  tft.print(ok ? "SPI read-back: OK" : "SPI read-back: none");

  tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);
  tft.setCursor(8, 80);
  tft.print("Size: ");
  tft.print(tft.width());
  tft.print(" x ");
  tft.print(tft.height());

  // Colour bar along the bottom
  const uint16_t bar[] = { ILI9341_RED, ILI9341_ORANGE, ILI9341_YELLOW,
                           ILI9341_GREEN, ILI9341_CYAN, ILI9341_BLUE,
                           ILI9341_MAGENTA, ILI9341_WHITE };
  int16_t bw = tft.width() / 8;
  for (uint8_t i = 0; i < 8; i++) {
    tft.fillRect(i * bw, tft.height() - 24, bw, 24, bar[i]);
  }
}

/* ----------------------------- API -------------------------------------- */
void setup_display() {
#if TFT_LED >= 0
  pinMode(TFT_LED, OUTPUT);
  digitalWrite(TFT_LED, HIGH);          // backlight on
#endif

  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin(TFT_SPI_HZ);
  tft.setRotation(TFT_ROTATION);

  Serial.println("ILI9341 register read-back:");
  bool ok = readRegisters();
  if (ok) {
    Serial.println("ILI9341 is connected");
  } else {
    Serial.println("ILI9341 does not respond over MISO.");
    Serial.println("  If the screen shows the tests, the display works and");
    Serial.println("  only SDO (MISO) is not connected.");
    Serial.println("  If the screen stays white: check CS, DC, RESET, SCK, SDI, VCC.");
  }

  colourTest();
  shapeTest();
  rotationTest();
  drawMainScreen(ok);

  Serial.println("Done! Counter running...");
}

void loop_display() {
  if (millis() - lastUpdate < 1000) return;
  lastUpdate = millis();
  counter++;

  tft.setTextSize(3);
  tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);   // background erases old digits
  tft.setCursor(8, 120);
  tft.print("Count: ");
  tft.print(counter);
  tft.print("   ");

  Serial.print("Count: ");
  Serial.println(counter);
}
