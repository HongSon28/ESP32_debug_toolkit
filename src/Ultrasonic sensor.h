#pragma once
/*
 * HC-SR04 Ultrasonic Distance Sensor Plugin for ESP32 Debug Toolkit
 *
 * --- How to use ---
 * 1. Connect the HC-SR04 to the ESP32:
 *    - VCC  -> VIN (5V)
 *    - GND  -> GND
 *    - Trig -> GPIO 12
 *    - Echo -> GPIO 14 (with a voltage divider)
 * 2. No library is needed for this sensor.
 */

#include <Arduino.h>

// --- Configuration ---
const int trigPin = 12;
const int echoPin = 14;

// --- Variables ---
unsigned long duration; // To store the travel time of the sound wave (us)
float distance;         // To store the calculated distance (cm)

void setup_device() {
    // Serial is already started by debugkit.ino
    Serial.println("--- HC-SR04 Initializing ---");
    pinMode(trigPin, OUTPUT); // The trigPin will send a pulse out
    pinMode(echoPin, INPUT);  // The echoPin will listen for a pulse in
    Serial.println("Ready to measure distance.");
}

void loop_device() {
    // --- Step 1: Send the Trigger Pulse ---
    // First, make sure the trigPin is clear (LOW)
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    // Now, send the 10 microsecond "ping" to start the measurement
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // --- Step 2: Read the Echo Pulse ---
    // This function waits for the echoPin to go HIGH, starts timing,
    // and returns the duration in microseconds once the pin goes LOW.
    // 30 ms timeout covers the ~4 m maximum range; 0 means no echo.
    duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0) {
        Serial.println("No echo: out of range, or check ECHO wiring/divider and 5V power.");
        delay(500);
        return;
    }

    // --- Step 3: Calculate the Distance ---
    // Speed of sound is ~343 m/s or 0.0343 cm/us.
    // Distance = (Time * Speed) / 2  (Divide by 2 for there-and-back travel)
    distance = duration * 0.0343f / 2;

    // --- Step 4: Print the Result ---
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");

    delay(500); // Wait half a second before the next measurement
}
