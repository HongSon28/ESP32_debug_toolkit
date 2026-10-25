// LDR Module basic analog example

// The analog pin connected to the module's AO pin
const int ldrPin = 34;

void setup() {
   Serial.begin(115200);
   Serial.println("LDR Sensor ready!");
}

void loop() {
   // Read the analog value from the sensor
   int data = analogRead(ldrPin);

   Serial.print("Value: ");
   Serial.println(data);

   delay(500);
}
