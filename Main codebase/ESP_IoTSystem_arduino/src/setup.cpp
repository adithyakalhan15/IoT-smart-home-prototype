#include <Arduino.h>
#include <config.h>
#include <setup.h>

void setupPins() {
    // Input Pins
    pinMode(PIR_SENSOR_PIN, INPUT);
    pinMode(GAS_SENSOR_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);
    pinMode(TEMP_SENSOR_PIN, INPUT);
 
    // Output Pins
    // pinMode(LED_PIN, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    pinMode(LED_PIN, OUTPUT);
}