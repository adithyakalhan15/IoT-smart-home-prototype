// MQ-6 analog pin connection
#define MQ6_PIN A0  // Use an ADC-capable pin on ESP32

void setup() {
  Serial.begin(115200);
  pinMode(A0,INPUT); // ESP32 supports 12-bit ADC (0–4095)
  Serial.println("MQ-6 Gas Sensor Test - ESP32");
}

void loop() {
  int sensorValue = analogRead(MQ6_PIN);
  float voltage = sensorValue * (3.3 / 4095.0); // Convert ADC value to voltage

  Serial.print("Sensor Value: ");
  Serial.print(sensorValue);
  Serial.print("  |  Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(1000);  // Delay 1 second between readings
}
