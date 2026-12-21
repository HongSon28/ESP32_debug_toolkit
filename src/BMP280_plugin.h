#pragma once
/*
  BMP280 I2C test for ESP32_debug_toolkit
  Install Adafruit BMP280 Library and its dependencies in Library Manager.
  In debugkit.ino set ACTIVE_PLUGIN to 8. The plugin starts I2C itself.
  Open Serial Monitor at 115200 baud.

  Classic ESP32 DevKit wiring (other boards use their default Wire pins)
  VCC -> 3V3, GND -> GND, SDA/SDI -> GPIO21, SCL/SCK -> GPIO22.
  If exposed, tie CSB to 3V3 for I2C and SDO to GND (0x76) or 3V3 (0x77).
*/
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <math.h>

namespace bmp280_debug {
  Adafruit_BMP280 sensor;
  uint8_t address = 0;
  // Replace with current local sea-level pressure for better altitude estimates.
  constexpr float seaLevelHpa = 1013.25f;

  int chipId(uint8_t addr) {
    Wire.beginTransmission(addr);
    Wire.write(0xD0);
    if (Wire.endTransmission(false) != 0) return -1;
    if (Wire.requestFrom(addr, (uint8_t)1) != 1) return -1;
    return Wire.read();
  }
}

void setup_device() {
  using namespace bmp280_debug;
  static bool wireStarted = false;
  if (!wireStarted) {  // setup_device() is also called on retry
    Wire.begin();      // default I2C pins (SDA 21, SCL 22 on classic ESP32)
    wireStarted = true;
  }
  address = 0;
  for (uint8_t addr = 0x76; addr <= 0x77; ++addr) {
    int id = chipId(addr);
    if (id < 0) continue;
    Serial.printf("I2C 0x%02X, chip ID 0x%02X\n", addr, id);
    if (id != 0x58) {
      Serial.println(id == 0x60 ? "BME280 detected. Use a BME280 driver."
                                : "Expected BMP280 chip ID 0x58.");
      continue;
    }
    if (sensor.begin(addr)) {
      address = addr;
      // More oversampling and filtering reduce noise but respond more slowly.
      sensor.setSampling(Adafruit_BMP280::MODE_NORMAL,
                         Adafruit_BMP280::SAMPLING_X2,    // temperature
                         Adafruit_BMP280::SAMPLING_X16,   // pressure
                         Adafruit_BMP280::FILTER_X16,
                         Adafruit_BMP280::STANDBY_MS_500);
      Serial.println("BMP280 connected");
      delay(100);
      return;
    }
    Serial.println("BMP280 initialization failed.");
  }
  Serial.println("Check power, SDA, SCL and CSB. Retrying in 2 seconds.");
}

void loop_device() {
  using namespace bmp280_debug;
  if (!address) {
    delay(2000);
    setup_device();
    return;
  }
  if (chipId(address) != 0x58) {
    Serial.println("BMP280 connection lost. Retrying.");
    address = 0;
    return;
  }
  const float temp = sensor.readTemperature();
  const float hpa = sensor.readPressure() / 100.0f;
  if (!isfinite(temp) || !isfinite(hpa) || temp < -40 || temp > 85 ||
      hpa < 300 || hpa > 1100) {
    Serial.println("Invalid or out-of-range reading. Retrying.");
    address = 0;
    return;
  }
  const float altitude = 44330.0f * (1.0f - powf(hpa / seaLevelHpa, 0.1903f));
  Serial.printf("%.2f C | %.2f hPa | Estimated altitude %.1f m\n", temp, hpa, altitude);
  delay(1000);
}
