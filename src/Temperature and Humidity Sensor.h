#pragma once
/*
 * DHT11 Temperature & Humidity Sensor Plugin for ESP32 Debug Toolkit
 *
 * --- How to use ---
 * 1. Connect the DHT11 to the ESP32:
 *    - VCC / + -> 3.3V
 *    - GND / - -> GND
 *    - DATA    -> GPIO 23 (or any other digital pin)
 *    A bare 4-pin DHT11 needs a 10 kOhm pull-up from DATA to 3.3V
 *    (pin 3 is not connected). 3-pin modules already have one on board.
 * 2. Make sure the 'DHT sensor library' by Adafruit is installed.
 */

#include <Arduino.h>
#include "DHT.h"

// --- Configuration ---
#define DHTPIN 23       // The ESP32 pin connected to the DATA pin of the DHT11
#define DHTTYPE DHT11   // We are using the DHT11 model

// Create an instance of the DHT sensor
DHT dht(DHTPIN, DHTTYPE);

void setup_device() {
    Serial.println("--- DHT11 Initializing ---");
    dht.begin(); // Initialize communication with the sensor
    Serial.println("Ready to read from DHT11.");
}

void loop_device() {
    // It's recommended to wait 2 seconds between readings for the DHT11
    delay(2000);

    // Read the humidity and temperature from the sensor
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature(); // Read in Celsius (default)

    // Check if any readings failed. This is an IMPORTANT step!
    if (isnan(humidity) || isnan(temperature)) {
        Serial.println("Failed to read from DHT sensor!");
        return; // Exit the function early if there's an error
    }

    // If the readings were successful, print them
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print("%  |  ");
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println("°C");
}
