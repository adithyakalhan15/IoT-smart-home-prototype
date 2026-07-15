#ifndef BUZZER_CONTROL_H
#define BUZZER_CONTROL_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

// Enum to define different buzzer commands
typedef enum {
    BUZZER_CMD_OFF,
    BUZZER_CMD_SHORT_BEEP,
    BUZZER_CMD_ALARM_PULSE
} BuzzerCommand;

void setupBuzzerTask();
void sendBuzzerCommand(BuzzerCommand cmd);

#endif // BUZZER_CONTROL_H