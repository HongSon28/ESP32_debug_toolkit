# ESP32 Debug Toolkit for Escendo #

## Description ##
- The kit is used to test peripheral devices such as sensors, displays, etc.
- It can be used as quick test for quality control or competition day debug

## How to use ##
- Include the plugin header file into the main code
- Upload and connect the devices as described inside the plugin

## How to develop ##
- Create a header file name "Device_plugin.h" (for example "MPU6500_plugin.h")
- In the header file, write 2 functions: setup_device() and loop_device(), which correspond to setup() and loop() in a normal program.
- Write the instruction clearly using comments inside the file
- Update the device in README.md, including name, interface, dependencies
- Create a Pull Request

## Supported device list ##
| Device name | Interface | Dependencies |
| :---     | :---    | :---     |
| MPU6500 | I2C | MPU9250_WE by Wolfgang |
| RC522 | SPI  | MFRC522 by GithubCommunity  |
| DHT11 | Digital | DHT sensor library by Adafruit |
| HC-SR04 | Digital | None |
| LDR (LM393) | Analog | None |
| ILI9341 TFT | SPI | Adafruit ILI9341, Adafruit GFX Library |
| MAX30102 | I2C | SparkFun MAX3010x Pulse and Proximity Sensor Library |
| QMC5883L | I2C | QMC5883LCompass by MPrograms |
