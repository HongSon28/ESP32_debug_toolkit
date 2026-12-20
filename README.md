# Escendo 2027 ESP32 Debug Toolkit

Arduino tests for the sensors, readers and displays used at Escendo 2027. Find your component below, open its header for the wiring instructions, then [run the test](#run-a-test) on its own before adding it to your project.

> **Before wiring**  
> The pin numbers assume a classic ESP32 DevKit. Disconnect power before changing connections, share ground and keep GPIO signals at or below 3.3 V. Check the labels on your board because pin order varies between breakouts.
>
> Preview renders come from [Escendo 3D Model Sensor and Components](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components). Select a render to see its model, author credits and source. The seven-segment preview shows the expected output.

## Sensors

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/bmp280/preview.png" width="180" alt="BMP280 barometer">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/bmp280) | **BMP280 barometer**<br><sub>I²C · SDA 21, SCL 22</sub> | [BMP280_plugin.h](BMP280_plugin.h)<br><sub>Adafruit BMP280 Library</sub> | Check pressure in hPa and estimated altitude in metres. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/dht11/preview.png" width="180" alt="DHT11 temperature and humidity sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/dht11) | **DHT11 temperature and humidity sensor**<br><sub>Digital · DATA 23</sub> | [Temperature and Humidity Sensor.h](Temperature%20and%20Humidity%20Sensor.h)<br><sub>DHT sensor library by Adafruit</sub> | Look for temperature in °C and relative humidity in %. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/hc-sr04-ultrasonic/preview.png" width="180" alt="HC-SR04 ultrasonic sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/hc-sr04-ultrasonic) | **HC-SR04 ultrasonic sensor**<br><sub>TRIG 12 · ECHO 14 via divider</sub> | [Ultrasonic sensor.h](Ultrasonic%20sensor.h)<br><sub>No extra library</sub> | Move a flat target from 10 to 30 cm. The reading should increase. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/ldr-gl5549/preview.png" width="180" alt="GL55 light-dependent resistor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/ldr-gl5549) | **GL55 light-dependent resistor**<br><sub>Analog · GPIO 34</sub> | [LDR_plugin.h](LDR_plugin.h)<br><sub>No extra library</sub> | Cover and uncover the LDR. With the divider below, brighter light raises the reading. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/max30102-pulse-oximeter/preview.png" width="180" alt="MAX30102 heart rate and SpO₂ sensor">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/max30102-pulse-oximeter) | **MAX30102 heart rate and SpO₂ sensor**<br><sub>I²C · SDA 21, SCL 22</sub> | [max30102_test.h](max30102_test.h)<br><sub>SparkFun MAX3010x Pulse and Proximity Sensor Library</sub> | Rest a finger on the sensor and watch the signal change. For demonstration only. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/mpu-92-65/preview.png" width="180" alt="MPU-92/65 shown">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/mpu-92-65) | **MPU6500 accelerometer and gyroscope**<br><sub>I²C · SDA 21, SCL 22 · 0x68<br>MPU-92/65 shown</sub> | [MPU6500_plugin.h](MPU6500_plugin.h)<br><sub>MPU9250_WE by Wolfgang Ewald</sub> | Keep it still during calibration, then tilt it and watch the axes change. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/gy-271-compass/preview.png" width="180" alt="HMC5883L shown for shape only">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/gy-271-compass) | **QMC5883L magnetometer**<br><sub>I²C · SDA 21, SCL 22 · 0x0D<br>HMC5883L shown for shape only</sub> | [qmc5883_test.h](qmc5883_test.h)<br><sub>QMC5883LCompass by MPrograms</sub> | Rotate the board away from metal and watch the axes change. |

## Components and displays

| Preview | Component | Test file and library | What to check |
|---|---|---|---|
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/sensors/rc522-rfid/preview.png" width="180" alt="MFRC522 RFID reader">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/sensors/rc522-rfid) | **MFRC522 RFID reader**<br><sub>SPI · SS 5, RST 22</sub> | [RC522_plugin.h](RC522_plugin.h)<br><sub>MFRC522 by GithubCommunity</sub> | Present a compatible tag and check its UID in Serial Monitor. |
| [<img src="https://raw.githubusercontent.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/main/components/tft-2.8-ili9341/preview.png" width="180" alt="ILI9341 2.8″ TFT display">](https://github.com/Aqid2108/Escendo-3D-Model-Sensor-and-Components/tree/main/components/tft-2.8-ili9341) | **ILI9341 2.8″ TFT display**<br><sub>SPI · 240 × 320 · CS 5, DC 27, RST 33, LED 32</sub> | [tft_ili9341_test.h](tft_ili9341_test.h)<br><sub>Adafruit ILI9341 and Adafruit GFX Library</sub> | Check the graphics for missing rows and incorrect colors. |
| **`18` → `88`**<br>`00` → `99` | **Two-digit seven-segment display**<br><sub>GPIO · A–G on 12–18, digits on 21 and 22</sub> | [SevenSegment_plugin.h](SevenSegment_plugin.h)<br><sub>No extra library</sub> | Look for 18, then 88, followed by a repeating count from 00 to 99. |

## Run a test

1. Install **esp32 by Espressif Systems** in Arduino IDE Boards Manager. Select your board and USB port.
2. Place [debugkit.ino](debugkit.ino) and your chosen header together in a folder named `debugkit`. Install the library listed above and its dependencies through Library Manager.
3. Open the sketch. Replace the MPU6500 include with the exact filename from the table. Keep only one device header active.
4. **Keep `Wire.begin();` only for the MPU6500 and BMP280.** Remove it for every other test. The MAX30102 and QMC5883L start I²C themselves. The RFID reader and seven-segment display use I²C pins for other functions.
5. Keep `setup_device();` and `loop_device();` for most headers. For these three, replace those calls as shown.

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

- **HC-SR04** — For a 5 V module, connect ECHO through 1 kΩ to GPIO 14 and connect 2 kΩ from GPIO 14 to ground.
- **GL55** — Wire `3V3 → LDR → GPIO 34 → 10 kΩ → GND`. For a 3.3 V LM393 module, connect AO to GPIO 34 instead.
- **SPI** — Use SCK 18, MOSI 23 and MISO 19. MISO is optional for the TFT. Power the RC522 from 3.3 V.
- **Seven-segment display** — Use a bare two-digit display with a separate 1 kΩ resistor on each segment A–G. Leave DP disconnected. The default is common cathode. Set `commonAnode` to `true` for common anode. If boot fails, check GPIO 12 and 15 and follow the alternate wiring in the header.

## Contributing

Add a `Device_plugin.h` file with `setup_device()` and `loop_device()`. Document the wiring, libraries and expected result, then add a row to the relevant table. Include the board model, build result and any observed readings or display photos in your pull request.

