/*
 * ESP32 Debug Toolkit for Escendo
 *
 * Select ONE device to test by changing ACTIVE_PLUGIN.
 *
 *  1 = MPU6500 IMU Sensor
 *  2 = MQ135 Air Quality Sensor
 *  3 = BH1750 Ambient Light Sensor
 *  4 = KY-002 Vibration Sensor
 *  5 = IR Transmitter and Receiver
 *  6 = YL69 Soil Moisture Sensor
 *  7 = WS2812 RGB LED 4x4 Matrix
 *  8 = BMP280 Barometer
 *  9 = DHT11 Temperature and Humidity Sensor
 * 10 = HC-SR04 Ultrasonic Distance Sensor
 * 11 = GL55 Light-Dependent Resistor (LDR)
 * 12 = MAX30102 Heart Rate and SpO2 Sensor
 * 13 = QMC5883L Magnetometer
 * 14 = MFRC522 RFID Reader
 * 15 = Two-Digit Seven-Segment Display
 * 16 = ILI9341 2.8" TFT Display
 *
 * Serial Monitor: 115200 baud
 */

#define ACTIVE_PLUGIN 1

// Include only the selected plugin
#if ACTIVE_PLUGIN == 1
  #include "src/MPU6500_plugin.h"

#elif ACTIVE_PLUGIN == 2
  #include "src/MQ135_plugin.h"

#elif ACTIVE_PLUGIN == 3
  #include "src/BH1750_plugin.h"

#elif ACTIVE_PLUGIN == 4
  #include "src/KY002_plugin.h"

#elif ACTIVE_PLUGIN == 5
  #include "src/IR_plugin.h"

#elif ACTIVE_PLUGIN == 6
  #include "src/YL69_plugin.h"

#elif ACTIVE_PLUGIN == 7
  #include "src/WS2812_plugin.h"

#elif ACTIVE_PLUGIN == 8
  #include "src/BMP280_plugin.h"

#elif ACTIVE_PLUGIN == 9
  #include "src/Temperature and Humidity Sensor.h"

#elif ACTIVE_PLUGIN == 10
  #include "src/Ultrasonic sensor.h"

#elif ACTIVE_PLUGIN == 11
  #include "src/LDR_plugin.h"

#elif ACTIVE_PLUGIN == 12
  #include "src/max30102_test.h"      // starts I2C itself
  #define setup_device setup_max30102
  #define loop_device  loop_max30102

#elif ACTIVE_PLUGIN == 13
  #include "src/qmc5883_test.h"       // starts I2C itself
  #define setup_device setup_qmc5883
  #define loop_device  loop_qmc5883

#elif ACTIVE_PLUGIN == 14
  #include "src/RC522_plugin.h"

#elif ACTIVE_PLUGIN == 15
  #include "src/SevenSegment_plugin.h" // GPIO 21/22 are digit outputs, no I2C

#elif ACTIVE_PLUGIN == 16
  #include "src/tft_ili9341_test.h"
  #define setup_device setup_display
  #define loop_device  loop_display

#else
  #error "Invalid ACTIVE_PLUGIN selection!"
#endif

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("==========================");
  Serial.println(" ESP32 Debug Toolkit");
  Serial.println("==========================");

  // Initialize selected device (I2C plugins start the I2C bus themselves)
  setup_device();
}

void loop() {
  // Run selected device test
  loop_device();
}
