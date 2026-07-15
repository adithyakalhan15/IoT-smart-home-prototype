#include "DHT.h"

#define DHTPIN 14      // Your GPIO
#define DHTTYPE DHT11 // or DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  Serial.print(temp);
  Serial.print(" -- ");
  Serial.println(hum);
  delay(2000);
}
