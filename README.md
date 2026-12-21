# Escendo 2027 ESP32 Debug Toolkit

Arduino tests for the sensors, readers and displays used at Escendo 2027. Find your component below, open its header for the wiring instructions, then [run the test](#run-a-test) on its own before adding it to your project.

## Sensors

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| — | **BH1750 ambient light sensor**<br><sub>I²C · SDA 21, SCL 22 · 0x23</sub> | [BH1750_plugin.h](src/BH1750_plugin.h)<br><sub>BH1750 by Christopher Laws</sub> | Cover and uncover the sensor. The lux reading should fall and rise. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/bmp280/preview.png" width="180" alt="BMP280 barometer">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/bmp280) | **BMP280 barometer**<br><sub>I²C · SDA 21, SCL 22</sub> | [BMP280_plugin.h](src/BMP280_plugin.h)<br><sub>Adafruit BMP280 Library</sub> | Check pressure in hPa and estimated altitude in metres. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/dht11/preview.png" width="180" alt="DHT11 temperature and humidity sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/dht11) | **DHT11 temperature and humidity sensor**<br><sub>Digital · DATA 23</sub> | [Temperature and Humidity Sensor.h](src/Temperature%20and%20Humidity%20Sensor.h)<br><sub>DHT sensor library by Adafruit</sub> | Look for temperature in °C and relative humidity in %. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/hc-sr04-ultrasonic/preview.png" width="180" alt="HC-SR04 ultrasonic sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/hc-sr04-ultrasonic) | **HC-SR04 ultrasonic sensor**<br><sub>TRIG 12 · ECHO 14 via divider</sub> | [Ultrasonic sensor.h](src/Ultrasonic%20sensor.h)<br><sub>No extra library</sub> | Move a flat target from 10 to 30 cm. The reading should increase. "No echo" points to wiring, power or a target out of range. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/ldr-gl5549/preview.png" width="180" alt="GL55 light-dependent resistor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/ldr-gl5549) | **GL55 light-dependent resistor**<br><sub>Analog · GPIO 34</sub> | [LDR_plugin.h](src/LDR_plugin.h)<br><sub>No extra library</sub> | Cover and uncover the LDR. With the divider below, brighter light raises the reading. |
| — | **KY-002 vibration switch**<br><sub>Digital · S 27</sub> | [KY002_plugin.h](src/KY002_plugin.h)<br><sub>No extra library</sub> | Tap the module. Each tap should print one vibration event with its edge count. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/max30102-pulse-oximeter/preview.png" width="180" alt="MAX30102 heart rate and SpO₂ sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/max30102-pulse-oximeter) | **MAX30102 heart rate and SpO₂ sensor**<br><sub>I²C · SDA 21, SCL 22</sub> | [max30102_test.h](src/max30102_test.h)<br><sub>SparkFun MAX3010x Pulse and Proximity Sensor Library</sub> | Rest a finger on the sensor and watch the signal change. For demonstration only. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/mpu-92-65/preview.png" width="180" alt="MPU-92/65 shown">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/mpu-92-65) | **MPU6500 accelerometer and gyroscope**<br><sub>I²C · SDA 21, SCL 22 · 0x68<br>MPU-92/65 shown</sub> | [MPU6500_plugin.h](src/MPU6500_plugin.h)<br><sub>MPU9250_WE by Wolfgang Ewald</sub> | Check the printed WHO_AM_I (0x70 = MPU6500). Keep it still during calibration, then tilt it and watch the axes change. |
| — | **MQ135 air quality sensor**<br><sub>Analog · AO 34 via divider</sub> | [MQ135_plugin.h](src/MQ135_plugin.h)<br><sub>No extra library</sub> | After warm-up, hold it near alcohol or breath and watch the module AO voltage rise. "SATURATED" means the divider or supply is wrong. Readings are not calibrated ppm. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/gy-271-compass/preview.png" width="180" alt="HMC5883L shown for shape only">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/gy-271-compass) | **QMC5883L magnetometer**<br><sub>I²C · SDA 21, SCL 22 · 0x0D<br>HMC5883L shown for shape only</sub> | [qmc5883_test.h](src/qmc5883_test.h)<br><sub>QMC5883LCompass by MPrograms</sub> | Rotate the board away from metal and watch the axes change. |
| — | **YL-69 soil moisture probe**<br><sub>Analog · AO 35</sub> | [YL69_plugin.h](src/YL69_plugin.h)<br><sub>No extra library</sub> | Compare the reading in air, dry soil and wet soil. A higher reading means drier. Calibrate per probe. |

## Components and displays

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/rc522-rfid/preview.png" width="180" alt="MFRC522 RFID reader">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/rc522-rfid) | **MFRC522 RFID reader**<br><sub>SPI · SS 5, RST 22</sub> | [RC522_plugin.h](src/RC522_plugin.h)<br><sub>MFRC522 by GithubCommunity</sub> | Present a compatible tag and check its UID in Serial Monitor. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/tft-2.8-ili9341/preview.png" width="180" alt="ILI9341 2.8″ TFT display">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/tft-2.8-ili9341) | **ILI9341 2.8″ TFT display**<br><sub>SPI · 240 × 320 · CS 5, DC 27, RST 33, LED 32</sub> | [tft_ili9341_test.h](src/tft_ili9341_test.h)<br><sub>Adafruit ILI9341 and Adafruit GFX Library</sub> | Check the graphics for missing rows and incorrect colors. |
| **`18` → `88`**<br>`00` → `99` | **Two-digit seven-segment display**<br><sub>GPIO · A–G on 12–18, digits on 21 and 22</sub> | [SevenSegment_plugin.h](src/SevenSegment_plugin.h)<br><sub>No extra library</sub> | Look for 18, then 88, followed by a repeating count from 00 to 99. |
| — | **IR transmitter and receiver loopback**<br><sub>Digital · TX 25 via driver, RX 26 · 38 kHz</sub> | [IR_plugin.h](src/IR_plugin.h)<br><sub>IRremote by Armin Joachimsmeyer</sub> | Face TX at RX. Each NEC 0x34 frame sent every 2 s should be decoded. |
| — | **WS2812 4×4 RGB LED matrix**<br><sub>Digital · DIN 18 · external 5 V</sub> | [WS2812_plugin.h](src/WS2812_plugin.h)<br><sub>Adafruit NeoPixel</sub> | Every LED steps through red, green, blue and white, one second each. An LED that is dark or wrong in any step has a bad channel; all LEDs after a point failing points to the data line. |

## Run a test

1. Install **esp32 by Espressif Systems** in Arduino IDE Boards Manager. Select your board and USB port.
2. Put [debugkit.ino](debugkit.ino) and the whole [src](src) folder together in a folder named `debugkit`. Arduino only builds headers from the sketch folder and its `src` subfolder. Install the library listed above and its dependencies through Library Manager.
3. Open the sketch and set `ACTIVE_PLUGIN` at the top of `debugkit.ino` to your device's number. The sketch includes the matching header and calls the right setup and loop functions. Each I²C plugin starts the I²C bus itself.

| # | Device | # | Device |
|---|---|---|---|
| 1 | MPU6500 | 9 | DHT11 |
| 2 | MQ135 | 10 | HC-SR04 |
| 3 | BH1750 | 11 | GL55 LDR |
| 4 | KY-002 | 12 | MAX30102 |
| 5 | IR loopback | 13 | QMC5883L |
| 6 | YL-69 | 14 | MFRC522 RFID |
| 7 | WS2812 matrix | 15 | Seven-segment display |
| 8 | BMP280 | 16 | ILI9341 TFT |

Upload the sketch and open **Serial Monitor at 115200 baud**. Press EN to replay startup. For display tests, check the screen or digits directly.

<details>
<summary>Standalone sketch for the BMP280 (without debugkit.ino)</summary>

```cpp
#include "src/BMP280_plugin.h"

void setup() {
  Serial.begin(115200);
  setup_device();  // starts I2C itself
}

void loop() {
  loop_device();
}
```

The plugin checks 0x76 and 0x77. Set `seaLevelHpa` to the current local sea-level pressure for a better altitude estimate.

</details>

## Wiring notes

ESP32 GPIO pins use 3.3 V logic. Never connect a 5 V sensor output straight to a GPIO pin. Use a divider or level shifter, and give high-current modules their own supply.

- **HC-SR04** — For a 5 V module, connect ECHO through 1 kΩ to GPIO 14 and connect 2 kΩ from GPIO 14 to ground.
- **DHT11** — A bare 4-pin sensor needs a 10 kΩ pull-up from DATA to 3.3 V. Three-pin modules already include it.
- **GL55** — Wire `3V3 → LDR → GPIO 34 → 10 kΩ → GND`. For a 3.3 V LM393 module, connect AO to GPIO 34 instead.
- **SPI** — Use SCK 18, MOSI 23 and MISO 19. MISO is optional for the TFT. Power the RC522 from 3.3 V.
- **Seven-segment display** — Use a bare two-digit display with a separate 1 kΩ resistor on each segment A–G. Leave DP disconnected. The default is common cathode. Set `commonAnode` to `true` for common anode. If boot fails, check GPIO 12 and 15 and follow the alternate wiring in the header.
- **MQ135** — A 5 V module needs a divider on AO: `AO → 10 kΩ → GPIO 34 → 20 kΩ → GND`. Leave DO unconnected and let the heater warm up first.
- **IR transmitter** — Drive the IR LED through a transistor and resistor from GPIO 25, never straight from the pin. Use a 38 kHz receiver such as the VS1838B.
- **WS2812 matrix** — Power it from a separate 5 V supply rated about 1 A, with a 1000 µF capacitor across 5 V and GND. Feed DIN through a 330–470 Ω resistor, ideally via a 74AHCT125 level shifter. Share ground with the ESP32. GPIO 18 is also SPI SCK, so do not combine it with SPI tests.

## Contributing

Add a `src/Device_plugin.h` file with `setup_device()` and `loop_device()`, then give it a new `ACTIVE_PLUGIN` number in `debugkit.ino`. Document the wiring, libraries and expected result, then add a row to the relevant table. Include the board model, build result and any observed readings or display photos in your pull request.
