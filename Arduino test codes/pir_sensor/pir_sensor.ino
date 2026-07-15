// Define the PIR sensor input pin
#define PIR_PIN 14  // Change to your actual GPIO pin

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  Serial.println("PIR Sensor Test - ESP32");
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);

  if (motionDetected == HIGH) {
    Serial.println("Motion Detected! 👀");
  } else {
    Serial.println("No motion...");
  }

  delay(1000); // Adjust as needed
}
