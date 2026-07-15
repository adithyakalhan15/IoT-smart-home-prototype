#include "buzzer_control.h"
#include "config.h"

// Queue to hold buzzer commands
static QueueHandle_t buzzerQueue;

// The task that controls the buzzer
void buzzerTask(void *pvParameters) {
    BuzzerCommand cmd;
    bool alarmActive = false;

    while (true) {
        // Wait for a new command. The timeout allows the pulsing alarm to work
        // without needing a separate delay.
        if (xQueueReceive(buzzerQueue, &cmd, (alarmActive ? 250 : portMAX_DELAY) / portTICK_PERIOD_MS)) {
            // New command received, so reset current state
            alarmActive = false;
            digitalWrite(BUZZER_PIN, LOW);

            switch (cmd) {
                case BUZZER_CMD_SHORT_BEEP:
                    Serial.println("Buzzer: Short Beep");
                    digitalWrite(BUZZER_PIN, HIGH);
                    vTaskDelay(200 / portTICK_PERIOD_MS);
                    digitalWrite(BUZZER_PIN, LOW);
                    break;
                case BUZZER_CMD_ALARM_PULSE:
                    Serial.println("Buzzer: Alarm Pulse Activated");
                    alarmActive = true;
                    break;
                case BUZZER_CMD_OFF:
                default:
                    Serial.println("Buzzer: Off");
                    // State is already reset, do nothing
                    break;
            }
        }

        // If alarm is active, pulse the buzzer. This runs when xQueueReceive times out.
        if (alarmActive) {
            digitalWrite(BUZZER_PIN, HIGH);
            vTaskDelay(350 / portTICK_PERIOD_MS);
            digitalWrite(BUZZER_PIN, LOW);
        }
    }
}

void setupBuzzerTask() {
    buzzerQueue = xQueueCreate(5, sizeof(BuzzerCommand));
    xTaskCreate(buzzerTask, "Buzzer Task", 2048, NULL, 3, NULL);
}

void sendBuzzerCommand(BuzzerCommand cmd) {
    if (buzzerQueue != NULL) {
        xQueueSend(buzzerQueue, &cmd, (TickType_t)0); // Don't block if queue is full
    }
}