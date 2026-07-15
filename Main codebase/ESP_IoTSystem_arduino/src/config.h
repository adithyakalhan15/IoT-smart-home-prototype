// ==== defines the ports and static variables for the project ====
#ifndef CONFIG_H
#define CONFIG_H

// Define the DHT type
#define DHT_TYPE DHT11 // DHT11 or DHT22

//Analog readings
#define LDR_PIN 34 // LDR pin
#define TEMP_SENSOR_PIN 26 // Temperature sensor pin
#define GAS_SENSOR_PIN 32 // Gas sensor pin
#define ENERGY_SENSOR_PIN 35 // Energy sensor pin

//Digital readings
#define PIR_SENSOR_PIN 25 // PIR sensor pin

//Digital writings
#define LED_PIN 2 // LED pin
#define RELAY_PIN 14 // Relay pin
#define RELAY2_PIN 13 // Second Relay pin
#define BUZZER_PIN 33 // Buzzer pin

//IIC display
#define IIC_SDA_PIN 21 // IIC SDA pin
#define IIC_SCL_PIN 22 // IIC SCL pin

//RFID reader
#define RFID_SDA_PIN 5 // RFID SDA pin
#define RFID_RST_PIN 4 // RFID RST pin
#define RFID_CLK_PIN 18 // RFID CLK pin
#define RFID_MISO_PIN 19 // RFID MISO pin
#define RFID_MOSI_PIN 23 // RFID MOSI pin

// WiFi credentials
#define WIFI_SSID "A72_Adithya"
#define WIFI_PASSWORD "22222222"

//MQTT Broker credentials
#define MQTT_BROKER "e9059a17a50c44b186624aec9daf1f73.s1.eu.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_USER "Adithyakalhan"
#define MQTT_PASSWORD "DM15dakw"
#define MQTT_CLIENT_ID "ESP32Client" // unique per device

//Limits
#define TEMP_LIMIT_HIGH 30.0
#define TEMP_LIMIT_LOW 15.0
#define HUMIDITY_LIMIT_HIGH 70.0
#define HUMIDITY_LIMIT_LOW 30.0
#define GAS_LIMIT 0.05
#define LDR_LIMIT 1.5

#define VOLTAGE 5.0

#endif // CONFIG_H