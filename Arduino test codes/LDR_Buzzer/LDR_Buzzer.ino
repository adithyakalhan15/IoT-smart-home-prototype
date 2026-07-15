//#define LDR_PIN 34  // Use an ADC-capable pin (GPIO34 is good)
//
//void setup() {
//  Serial.begin(115200);
//  analogReadResolution(12); // ESP32 default is 12-bit (0–4095)
//}
//
//void loop() {
//  int ldrValue = analogRead(LDR_PIN);
//  float voltage = (ldrValue / 4095.0) * 3.3;  // Optional: calculate voltage
//
//  Serial.print("LDR Value: ");
//  Serial.print(ldrValue);
//  Serial.print(" | Voltage: ");
//  Serial.print(voltage);
//  Serial.println(" V");
//
//  delay(500);
//}

#define BUZZER_PIN 13

void setup() {
  ledcSetup(0, 1000, 8);      // channel 0, 1kHz frequency, 8-bit resolution
  ledcAttachPin(BUZZER_PIN, 0);
}

void loop() {
  ledcWrite(0, 127);  // 50% duty cycle = sound
  delay(500);
  ledcWrite(0, 0);    // No signal = silence
  delay(500);
}
