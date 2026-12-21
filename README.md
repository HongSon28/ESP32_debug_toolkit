# Escendo 2027 ESP32 Debug Toolkit

Arduino tests for the sensors, readers and displays used at Escendo 2027. Find your component below, open its header for the wiring instructions, then [run the test](#run-a-test) on its own before adding it to your project.

## Sensors

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| — | **BH1750 ambient light sensor**<br><sub>I²C · SDA 21, SCL 22 · 0x23</sub> | [BH1750_plugin.h](BH1750_plugin.h)<br><sub>BH1750 by Christopher Laws</sub> | Cover and uncover the sensor. The lux reading should fall and rise. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/bmp280/preview.png" width="180" alt="BMP280 barometer">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/bmp280) | **BMP280 barometer**<br><sub>I²C · SDA 21, SCL 22</sub> | [BMP280_plugin.h](BMP280_plugin.h)<br><sub>Adafruit BMP280 Library</sub> | Check pressure in hPa and estimated altitude in metres. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/dht11/preview.png" width="180" alt="DHT11 temperature and humidity sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/dht11) | **DHT11 temperature and humidity sensor**<br><sub>Digital · DATA 23</sub> | [Temperature and Humidity Sensor.h](Temperature%20and%20Humidity%20Sensor.h)<br><sub>DHT sensor library by Adafruit</sub> | Look for temperature in °C and relative humidity in %. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/hc-sr04-ultrasonic/preview.png" width="180" alt="HC-SR04 ultrasonic sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/hc-sr04-ultrasonic) | **HC-SR04 ultrasonic sensor**<br><sub>TRIG 12 · ECHO 14 via divider</sub> | [Ultrasonic sensor.h](Ultrasonic%20sensor.h)<br><sub>No extra library</sub> | Move a flat target from 10 to 30 cm. The reading should increase. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/ldr-gl5549/preview.png" width="180" alt="GL55 light-dependent resistor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/ldr-gl5549) | **GL55 light-dependent resistor**<br><sub>Analog · GPIO 34</sub> | [LDR_plugin.h](LDR_plugin.h)<br><sub>No extra library</sub> | Cover and uncover the LDR. With the divider below, brighter light raises the reading. |
| — | **KY-002 vibration switch**<br><sub>Digital · S 27</sub> | [KY002_plugin.h](KY002_plugin.h)<br><sub>No extra library</sub> | Tap the module. Each tap should print LOW/HIGH transitions. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/max30102-pulse-oximeter/preview.png" width="180" alt="MAX30102 heart rate and SpO₂ sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/max30102-pulse-oximeter) | **MAX30102 heart rate and SpO₂ sensor**<br><sub>I²C · SDA 21, SCL 22</sub> | [max30102_test.h](max30102_test.h)<br><sub>SparkFun MAX3010x Pulse and Proximity Sensor Library</sub> | Rest a finger on the sensor and watch the signal change. For demonstration only. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/mpu-92-65/preview.png" width="180" alt="MPU-92/65 shown">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/mpu-92-65) | **MPU6500 accelerometer and gyroscope**<br><sub>I²C · SDA 21, SCL 22 · 0x68<br>MPU-92/65 shown</sub> | [MPU6500_plugin.h](MPU6500_plugin.h)<br><sub>MPU9250_WE by Wolfgang Ewald</sub> | Keep it still during calibration, then tilt it and watch the axes change. |
| — | **MQ135 air quality sensor**<br><sub>Analog · AO 34 via divider</sub> | [MQ135_plugin.h](MQ135_plugin.h)<br><sub>No extra library</sub> | After warm-up, hold it near alcohol or breath and watch the voltage rise. Readings are not calibrated ppm. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/gy-271-compass/preview.png" width="180" alt="HMC5883L shown for shape only">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/gy-271-compass) | **QMC5883L magnetometer**<br><sub>I²C · SDA 21, SCL 22 · 0x0D<br>HMC5883L shown for shape only</sub> | [qmc5883_test.h](qmc5883_test.h)<br><sub>QMC5883LCompass by MPrograms</sub> | Rotate the board away from metal and watch the axes change. |
| — | **YL-69 soil moisture probe**<br><sub>Analog · AO 35</sub> | [YL69_plugin.h](YL69_plugin.h)<br><sub>No extra library</sub> | Compare the reading in air, dry soil and wet soil. Calibrate per probe. |

## Components and displays

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/rc522-rfid/preview.png" width="180" alt="MFRC522 RFID reader">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/rc522-rfid) | **MFRC522 RFID reader**<br><sub>SPI · SS 5, RST 22</sub> | [RC522_plugin.h](RC522_plugin.h)<br><sub>MFRC522 by GithubCommunity</sub> | Present a compatible tag and check its UID in Serial Monitor. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/tft-2.8-ili9341/preview.png" width="180" alt="ILI9341 2.8″ TFT display">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/tft-2.8-ili9341) | **ILI9341 2.8″ TFT display**<br><sub>SPI · 240 × 320 · CS 5, DC 27, RST 33, LED 32</sub> | [tft_ili9341_test.h](tft_ili9341_test.h)<br><sub>Adafruit ILI9341 and Adafruit GFX Library</sub> | Check the graphics for missing rows and incorrect colors. |
| **`18` → `88`**<br>`00` → `99` | **Two-digit seven-segment display**<br><sub>GPIO · A–G on 12–18, digits on 21 and 22</sub> | [SevenSegment_plugin.h](SevenSegment_plugin.h)<br><sub>No extra library</sub> | Look for 18, then 88, followed by a repeating count from 00 to 99. |
| — | **IR transmitter and receiver loopback**<br><sub>Digital · TX 25 via driver, RX 26 · 38 kHz</sub> | [IR_plugin.h](IR_plugin.h)<br><sub>IRremote by Armin Joachimsmeyer</sub> | Face TX at RX. Each NEC 0x34 frame sent every 2 s should be decoded. |
| — | **WS2812 4×4 RGB LED matrix**<br><sub>Digital · DIN 18 · external 5 V</sub> | [WS2812_plugin.h](WS2812_plugin.h)<br><sub>Adafruit NeoPixel</sub> | All 16 LEDs should light in a repeating red, green, blue sequence. A dark or wrong-coloured LED points to a bad pixel or data line. |

## Run a test

1. Install **esp32 by Espressif Systems** in Arduino IDE Boards Manager. Select your board and USB port.
2. Place [debugkit.ino](debugkit.ino) and your chosen header together in a folder named `debugkit`. Install the library listed above and its dependencies through Library Manager.
3. Open the sketch. If your device is in the `ACTIVE_PLUGIN` list at the top of `debugkit.ino` (MPU6500, MQ135, BH1750, KY-002, IR, YL-69, WS2812), set `ACTIVE_PLUGIN` to its number and go to the upload step.
4. For any other header, keep `ACTIVE_PLUGIN 1` and replace `#include "MPU6500_plugin.h"` with the exact filename from the table. Keep only one device header active.
5. **Keep `Wire.begin();` only for the MPU6500, BH1750 and BMP280.** For any other header placed in slot 1, delete the `Wire.begin();` line under `#if ACTIVE_PLUGIN == 1 || ACTIVE_PLUGIN == 3`. The MAX30102 and QMC5883L start I²C themselves. The RFID reader and seven-segment display use I²C pins for other functions.
6. Keep `setup_device();` and `loop_device();` for most headers. For these three, replace those calls as shown.

| Header | Inside `setup()` | Inside `loop()` |
|---|---|---|
| `max30102_test.h` | `setup_max30102();` | `loop_max30102();` |
| `qmc5883_test.h` | `setup_qmc5883();` | `loop_qmc5883();` |
| `tft_ili9341_test.h` | `setup_display();` | `loop_display();` |

Upload the sketch and open **Serial Monitor at 115200 baud**. Press EN to replay startup. For display tests, check the screen or digits directly.

<details>
<summary>Example sketch for the BMP280</summary>

```cpp
#include "BMP280_plugin.h"

void setup() {
  Serial.begin(115200);
  Wire.begin();
  setup_device();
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
- **GL55** — Wire `3V3 → LDR → GPIO 34 → 10 kΩ → GND`. For a 3.3 V LM393 module, connect AO to GPIO 34 instead.
- **SPI** — Use SCK 18, MOSI 23 and MISO 19. MISO is optional for the TFT. Power the RC522 from 3.3 V.
- **Seven-segment display** — Use a bare two-digit display with a separate 1 kΩ resistor on each segment A–G. Leave DP disconnected. The default is common cathode. Set `commonAnode` to `true` for common anode. If boot fails, check GPIO 12 and 15 and follow the alternate wiring in the header.
- **MQ135** — A 5 V module needs a divider on AO: `AO → 10 kΩ → GPIO 34 → 20 kΩ → GND`. Leave DO unconnected and let the heater warm up first.
- **IR transmitter** — Drive the IR LED through a transistor and resistor from GPIO 25, never straight from the pin. Use a 38 kHz receiver such as the VS1838B.
- **WS2812 matrix** — Power it from a separate 5 V supply rated about 1 A, with a 1000 µF capacitor across 5 V and GND. Feed DIN through a 330–470 Ω resistor, ideally via a 74AHCT125 level shifter. Share ground with the ESP32. GPIO 18 is also SPI SCK, so do not combine it with SPI tests.

## Contributing

Add a `Device_plugin.h` file with `setup_device()` and `loop_device()`. Document the wiring, libraries and expected result, then add a row to the relevant table. Include the board model, build result and any observed readings or display photos in your pull request.
