#include "pir_sensor.h"
#include "config.h"
#include "buzzer_control.h"
#include <Arduino.h>

void pirSensorTask(void *pvParameters) {
    int lastPirState = LOW;
    while (true) {
        int pirState = digitalRead(PIR_SENSOR_PIN);

        if (pirState != lastPirState) {
            if (pirState == HIGH) {
                Serial.println("Motion detected! Triggering alarm.");
                // sendBuzzerCommand(BUZZER_CMD_ALARM_PULSE);
            } else {
                Serial.println("Motion stopped. Turning off alarm.");
                // sendBuzzerCommand(BUZZER_CMD_OFF);
            }
            lastPirState = pirState;
        }

        vTaskDelay(100 / portTICK_PERIOD_MS); // Check sensor every 100ms
    }
}

void setupPirTask() {
    xTaskCreate(pirSensorTask, "PIR Sensor Task", 2048, NULL, 2, NULL);
}