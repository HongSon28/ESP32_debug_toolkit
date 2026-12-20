# ESP32 Debug Toolkit for Escendo

Test one sensor or display at a time before connecting the rest of your project. Each header runs a small bench test. Most report to Serial Monitor, and the TFT test also draws directly on the screen.

## Run your first test

1. Install **esp32 by Espressif Systems** in Arduino IDE Boards Manager. Select your board and USB port.
2. Download the repository. Put [debugkit.ino](debugkit.ino) and the header you want to test together in a folder named `debugkit`. If the IDE offers to move the sketch, move the header alongside it.
3. Install the libraries in the table through Library Manager, including their dependencies. Power off before wiring. The pins below assume a classic ESP32 DevKit.
4. Replace the **entire contents** of your working copy of `debugkit.ino` with this example for the MPU6500. For a different device, use the filename and function names in the tables below.
5. Upload, open **Serial Monitor at 115200 baud**, then press EN to replay startup. Keep the MPU6500 flat and still during calibration.

```cpp
#include <Wire.h>
#include "MPU6500_plugin.h"

void setup() {
  Serial.begin(115200);
  Wire.begin();
  setup_device();
}

void loop() {
  loop_device();
}
```

## Choose a test

| Device and header | Interface and GPIO | Library Manager | What to check |
|---|---|---|---|
| [MPU6500](MPU6500_plugin.h) | I²C SDA 21, SCL 22, address 0x68 | MPU9250_WE by Wolfgang Ewald | Tilt the board and check that gravity shifts between axes. |
| [RFID RC522](RC522_plugin.h) | SPI SCK 18, MISO 19, MOSI 23, SS 5, RST 22 | MFRC522 by GithubCommunity | Present a compatible tag and check the UID. |
| [DHT11](Temperature%20and%20Humidity%20Sensor.h) | Digital DATA 23 | DHT sensor library by Adafruit | Check for temperature and humidity readings. |
| [HC-SR04](Ultrasonic%20sensor.h) | TRIG 12, ECHO 14 via divider | None | Move a flat target from 10 to 30 cm and check the distance increases. |
| [LDR module with LM393](LDR%20%28LM393%29.h) | Analog AO 34 | None | Cover and uncover the sensor. The raw reading should change. |
| [ILI9341 TFT](tft_ili9341_test.h) | SPI SCK 18, MOSI 23, optional MISO 19, CS 5, DC 27, RST 33, LED 32 | Adafruit ILI9341 and Adafruit GFX Library | Check the test graphics for missing rows or incorrect colors. |
| [MAX30102](max30102_test.h) | I²C SDA 21, SCL 22 | SparkFun MAX3010x Pulse and Proximity Sensor Library | Rest a finger on the sensor and check the signal. For demonstration only. |
| [QMC5883L](qmc5883_test.h) | I²C SDA 21, SCL 22, address 0x0D | QMC5883LCompass by MPrograms | Rotate the board away from metal and watch the axes change. |

### Match the sketch to the header

Keep exactly one device include. Remove the example’s `Wire.begin();` line except where indicated. Calling it for the RC522 can put SCL on its reset pin.

| Device | Call in setup after Serial starts | Call in loop |
|---|---|---|
| MPU6500 | `Wire.begin(); setup_device();` | `loop_device();` |
| RC522, DHT11 or HC-SR04 | `setup_device();` | `loop_device();` |
| ILI9341 | `setup_display();` | `loop_display();` |
| MAX30102 | `setup_max30102();` | `loop_max30102();` |
| QMC5883L | `setup_qmc5883();` | `loop_qmc5883();` |

**LDR exception** — The header defines both Arduino functions. Replace the whole sketch with the single line `#include "LDR (LM393).h"`. A bare GL55 needs a resistor divider to produce an analog voltage.

### Adding the BMP280

Copy `BMP280_plugin.h` beside the sketch and install **Adafruit BMP280 Library** with dependencies. Use the MPU6500 example with the device include changed to `#include "BMP280_plugin.h"`. Keep `Wire.begin();`. Connect 3V3, ground, SDA 21 and SCL 22. The plugin probes 0x76 and 0x77 and prints °C, hPa and estimated altitude. Set `seaLevelHpa` to current local sea-level pressure before judging the altitude.

## Wiring and troubleshooting

- **Protect the ESP32.** Use a common ground and 3.3 V logic. For a 5 V HC-SR04, connect ECHO through 1 kΩ to GPIO 14 and connect 2 kΩ from GPIO 14 to ground. Power the RC522 from 3.3 V.
- **No output?** Check the USB data cable, port and baud rate. Press EN. If boot fails, disconnect the module and check boot strap pins, especially GPIO 12.
- **Compile error?** Match filename case and spaces, check library dependencies and use the function names above. Duplicate setup or loop errors usually mean two sketches are active.
- **No I²C response?** Check SDA and SCL against the board pinout and verify that pull-ups go to 3.3 V. A matching address alone does not identify the chip.

## Contribute a test

Name the header `Device_plugin.h`. Define `void setup_device()` and `void loop_device()`. Document wiring, voltage limits, library names, bus initialization and an observable pass condition. Add a row above. In your pull request, include the board model, ESP32 core and library versions, compile result and a serial log or display photo. Mark untested hardware explicitly.
