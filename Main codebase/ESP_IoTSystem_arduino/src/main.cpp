//ledc problem check on that

#include <Arduino.h>
#include <config.h>
#include <DHT.h>
#include <setup.h>
#include "buzzer_control.h"
#include "pir_sensor.h"
#include "WiFi.h"
#include "Wire.h"
#include "SPI.h"
#include "MFRC522.h"
#include "WiFiClientSecure.h"
#include <LiquidCrystal_I2C.h> // Include the LiquidCrystal_I2C library for I2C LCD

#include "time.h"
#include <PubSubClient.h> // Include the PubSubClient library for MQTT

//Define the DHT 11 object
DHT dht(TEMP_SENSOR_PIN, DHT_TYPE);
WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);
LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 is a common I2C address for 16x2 LCDs
MFRC522 rfidReader(RFID_SDA_PIN, RFID_RST_PIN);

//Status handling
bool SystemUnlock = false;

struct DHT_data
{
    float temperature;
    float humidity;
} dht_data;
SemaphoreHandle_t dhtMutex;

struct GasNnLDRnPIR_data
{
  float gas;
  float ldr;
  float power;
  int pir;
} gasNnLDRnPIR_data;
SemaphoreHandle_t gasNnLDRnPIRMutex;

struct Light_data
{
  bool light1;
  bool light2;
} light_data;
SemaphoreHandle_t lightMutex;
SemaphoreHandle_t lcdMutex;

const char* root_ca =
"-----BEGIN CERTIFICATE-----\n"
"MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw\n"
"TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh\n"
"cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4\n"
"WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu\n"
"ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY\n"
"MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc\n"
"h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+\n"
"0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U\n"
"A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW\n"
"T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH\n"
"B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC\n"
"B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv\n"
"KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn\n"
"OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn\n"
"jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw\n"
"qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI\n"
"rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV\n"
"HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq\n"
"hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL\n"
"ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ\n"
"3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK\n"
"NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5\n"
"ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur\n"
"TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC\n"
"jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc\n"
"oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq\n"
"4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA\n"
"mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d\n"
"emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=\n"
"-----END CERTIFICATE-----";

const byte authorizedUIDs[][4] = {
  {0x4, 0xE2, 0x31, 0x3} // Example UID 1
};
const int authorizedCount = sizeof(authorizedUIDs) / sizeof(authorizedUIDs[0]);

// Function prototypes
void DHT11task(void *pvParameters);
void serialDisplayTask(void *pvParameters);
void readGasAndLDRAndPIR(void *pvParameters);
void WiFiTask(void *pvParameters);
void lightManage(void *pvParameters);
void connectToMQTT();
void callback(char* topic, byte* payload, unsigned int length);
void RFIDTask(void *pvParameters);
bool isAuthorizedCard(byte *uid, byte uidSize);

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(RELAY2_PIN, HIGH);

  setupPins();
  // setupBuzzerTask();
  setupPirTask();
  // sendBuzzerCommand(BUZZER_CMD_OFF);
  Wire.begin(IIC_SDA_PIN, IIC_SCL_PIN); // Use pins defined in config.h
  SPI.begin();
  lcd.init();
  lcd.backlight();
  rfidReader.PCD_Init();

  dhtMutex = xSemaphoreCreateMutex(); // Create a mutex for DHT sensor access
  gasNnLDRnPIRMutex = xSemaphoreCreateMutex(); // Create a mutex for Gas, LDR, and PIR sensor access
  lightMutex = xSemaphoreCreateMutex(); // Create a mutex for Light control access
  lcdMutex = xSemaphoreCreateMutex(); // Create a mutex for LCD access

  // Better task distribution between cores
  xTaskCreatePinnedToCore(DHT11task, "DHT11 Task", 2048, NULL, 1, NULL, 0);         // Move to core 0
  xTaskCreatePinnedToCore(serialDisplayTask, "Serial Display Task", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(readGasAndLDRAndPIR, "Gas and LDR and PIR Task", 2048, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(WiFiTask, "WiFi Task", 8192, NULL, 2, NULL, 1);           // Higher stack for SSL
  xTaskCreatePinnedToCore(lightManage, "Light Manage Task", 2048, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(RFIDTask, "RFID Task", 2048, NULL, 2, NULL, 1); 
}

void loop() {
  // Empty, as all work is done in FreeRTOS tasks
}

void DHT11task(void *pvParameters) {
  // Initialize the DHT sensor
  dht.begin();

  while (true){
    if(xSemaphoreTake(dhtMutex, portMAX_DELAY)) {
      float temp = dht.readTemperature();
      float hum = dht.readHumidity();

      // Check if any reads failed and exit early (to try again).
      if (!isnan(temp) && !isnan(hum)) {
        dht_data.temperature = temp;
        dht_data.humidity = hum;
      } else {
        Serial.println("Failed to read from DHT sensor!");
      }
      xSemaphoreGive(dhtMutex);
    }
    vTaskDelay(2000 / portTICK_PERIOD_MS); // Delay for 2 seconds before the next reading
  }
  
}

void serialDisplayTask(void *pvParameters) {
  while (true) {
    if (xSemaphoreTake(dhtMutex, portMAX_DELAY)) {
      // Display the DHT data on the Serial Monitor
      Serial.print("Temperature: ");
      Serial.print(dht_data.temperature);
      if (xSemaphoreTake(lcdMutex, portMAX_DELAY)) {
        lcd.setCursor(0, 0);
        lcd.print("Temp: ");
        lcd.print(dht_data.temperature);
        lcd.print("C");
        lcd.setCursor(0, 1);
        lcd.print("Hum: ");
        lcd.print(dht_data.humidity);
        lcd.print(" %");
        xSemaphoreGive(lcdMutex);
      }
      Serial.print(" °C, Humidity: ");
      Serial.print(dht_data.humidity);
      Serial.println(" %");
      // Only publish when values change significantly
      static float lastTemp = -100;
      static float lastHum = -100;
      if(mqttClient.connected()) {
        if (abs(dht_data.temperature - lastTemp) >= 0.1 || abs(dht_data.humidity - lastHum) >= 0.3) {
          lastTemp = dht_data.temperature;
          lastHum = dht_data.humidity;
          mqttClient.publish("home/livingroom/temperature", String(dht_data.temperature).c_str());
          mqttClient.publish("home/livingroom/humidity", String(dht_data.humidity).c_str());
        }
      }
      xSemaphoreGive(dhtMutex);
    }
    vTaskDelay(2000 / portTICK_PERIOD_MS);

    if (xSemaphoreTake(gasNnLDRnPIRMutex, portMAX_DELAY)) {
      // Display the Gas, LDR, and PIR data on the Serial Monitor
      Serial.print("Gas Sensor: ");
      Serial.print(gasNnLDRnPIR_data.gas);
      Serial.print(" V, LDR: ");
      Serial.print(gasNnLDRnPIR_data.ldr);
      Serial.print(" V, PIR: ");
      Serial.println(gasNnLDRnPIR_data.pir);

      if (xSemaphoreTake(lcdMutex, portMAX_DELAY)) {
        // Only clear LCD occasionally to reduce flicker
        static unsigned long lastClearTime = 0;
        unsigned long currentTime = millis();
        if (currentTime - lastClearTime > 10000) {
          lcd.clear();
          lastClearTime = currentTime;
        }
        static bool gasAlarmActive = false;
        if (gasNnLDRnPIR_data.gas > GAS_LIMIT) {
          if (!gasAlarmActive) {
            Serial.println("Warning: Gas limit exceeded!");
            tone(BUZZER_PIN,1000,200);
            gasAlarmActive = true;
          }
          lcd.setCursor(0, 0);
          lcd.print("Gas: Warning");
        } else {
          if (gasAlarmActive) {
            noTone(BUZZER_PIN);
            gasAlarmActive = false;
          }
          lcd.setCursor(0, 0);
          lcd.print("Gas: Normal  ");
        }

        if (gasNnLDRnPIR_data.ldr > LDR_LIMIT) {
          Serial.println("Warning: LDR limit exceeded!");
          lcd.setCursor(0, 1);
          lcd.print("LDR: Dark");
        } else {
          lcd.setCursor(0, 1);
          lcd.print("LDR: Normal");
        }
        xSemaphoreGive(lcdMutex);
      }

      // Group related MQTT publishes
      if(mqttClient.connected()) {
        mqttClient.publish("home/livingroom/gas", String(gasNnLDRnPIR_data.gas).c_str());
        mqttClient.publish("home/livingroom/ldr", String(gasNnLDRnPIR_data.ldr).c_str());
        mqttClient.publish("home/livingroom/power", String(gasNnLDRnPIR_data.power).c_str());
      }

      xSemaphoreGive(gasNnLDRnPIRMutex);
    }
    vTaskDelay(2000 / portTICK_PERIOD_MS); // Delay to match the sensor reading frequency
  }
}

void readGasAndLDRAndPIR(void *pvParameters) {
  while (true)
  {
    if(xSemaphoreTake(gasNnLDRnPIRMutex, portMAX_DELAY)) {
      // Read the gas sensor value
      gasNnLDRnPIR_data.gas = analogRead(GAS_SENSOR_PIN) * (3.3 / 4095.0); // Convert to voltage
      // Read the LDR value
      gasNnLDRnPIR_data.ldr = analogRead(LDR_PIN) * (3.3 / 4095.0); // Convert to voltage;
      gasNnLDRnPIR_data.power = analogRead(ENERGY_SENSOR_PIN) * (3.3 / 4095.0)*VOLTAGE-(5); // Convert to voltage
      // Read the PIR sensor value
      gasNnLDRnPIR_data.pir = digitalRead(PIR_SENSOR_PIN);
      xSemaphoreGive(gasNnLDRnPIRMutex);
    }
    vTaskDelay(500 / portTICK_PERIOD_MS); // Delay for 500 milliseconds before the next reading
  }
}

void setClock() {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Waiting for NTP time sync: ");
  time_t now = time(nullptr);
  while (now < 8 * 3600 * 2) {
    delay(500);
    Serial.print(".");
    now = time(nullptr);
  }
  Serial.println(" done!");
}

void WiFiTask(void *pvParameters) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi...");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
  Serial.println("WiFi connected.");
  setClock(); // Set system time for TLS

  espClient.setCACert(root_ca); // Set CA cert for TLS
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);

  while (true) {
    if (!mqttClient.connected()) {
      connectToMQTT();
    }
    mqttClient.loop();
    vTaskDelay(3000 / portTICK_PERIOD_MS);
  }
}

void lightManage(void *pvParameters){
  while(true){
    bool light1,light2;
    if(xSemaphoreTake(gasNnLDRnPIRMutex, portMAX_DELAY)) {
        if((gasNnLDRnPIR_data.ldr > LDR_LIMIT && gasNnLDRnPIR_data.pir == HIGH)) {
          light1 = true;
          light2 = true;
        }else{
          light1 = false;
          light2 = false;
        }
        xSemaphoreGive(gasNnLDRnPIRMutex);
    }

    if (xSemaphoreTake(lightMutex, portMAX_DELAY)) {
      bool light11 = light_data.light1;
      bool light22 = light_data.light2;
      
      // Control the actual relays
      bool light1State = (light11 || light1);
      bool light2State = (light22 || light2);
      digitalWrite(RELAY_PIN, light1State ? LOW : HIGH);  // Assuming active LOW relay
      digitalWrite(RELAY2_PIN, light2State ? LOW : HIGH);
      
      if(mqttClient.connected()) {
        mqttClient.publish("home/livingroom/light1/status", light1State ? "ON" : "OFF");
        mqttClient.publish("home/livingroom/light2/status", light2State ? "ON" : "OFF");
      }
      xSemaphoreGive(lightMutex);
    }
    vTaskDelay(5000 / portTICK_PERIOD_MS);
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  if (xSemaphoreTake(lightMutex, portMAX_DELAY)) {
    // Handle both topics in a single mutex block
    String message = String((char*)payload).substring(0, length);
    
    if (strcmp(topic, "home/livingroom/light1/set") == 0) {
      light_data.light1 = (message == "ON");
    } else if (strcmp(topic, "home/livingroom/light2/set") == 0) {
      light_data.light2 = (message == "ON");
    } else {

    }
    
    xSemaphoreGive(lightMutex);
  }
}

void RFIDTask(void *pvParameters) {
  while (true) {
    if (rfidReader.PICC_IsNewCardPresent()) {
      if (rfidReader.PICC_ReadCardSerial()) {
        Serial.print("RFID UID:");
        for (byte i = 0; i < rfidReader.uid.size; i++) {
          Serial.print(" 0x");
          Serial.print(rfidReader.uid.uidByte[i], HEX);
        }
        Serial.println();
        // Validate card
        if (isAuthorizedCard(rfidReader.uid.uidByte, rfidReader.uid.size)) {
          Serial.println("Access Granted!");
          SystemUnlock = !SystemUnlock; //toggle
          digitalWrite(LED_PIN, SystemUnlock?HIGH:LOW);
          if(mqttClient.connected()) {
            mqttClient.publish("home/livingroom/lock", SystemUnlock ? "ON" : "OFF");
          }
          // Add your access logic here (e.g., unlock door, turn on relay)
        } else {
          Serial.println("Access Denied!");
          // Add your denial logic here (e.g., sound buzzer)
        }

        rfidReader.PICC_HaltA();
      }
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

bool isAuthorizedCard(byte *uid, byte uidSize) {
  for (int i = 0; i < authorizedCount; i++) {
    bool match = true;
    for (byte j = 0; j < uidSize; j++) {
      if (authorizedUIDs[i][j] != uid[j]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

void connectToMQTT() {
  // Connect to the MQTT broker
  while (!mqttClient.connected()) {
    Serial.print("Connecting to MQTT...");
    if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("Connected to MQTT.");
      mqttClient.subscribe("home/livingroom/light1/set");
      mqttClient.subscribe("home/livingroom/light2/set");
      mqttClient.setCallback(callback); // Set the MQTT callback function
    } else {
      Serial.print("Failed to connect to MQTT. Error: ");
      Serial.println(mqttClient.state());
      vTaskDelay(2000 / portTICK_PERIOD_MS); // Wait 2 seconds before retrying
    }
  }
}