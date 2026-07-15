#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // put your setup code here, to run once:
  // int result = myFunction(2, 3);
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Hello, ESP32!");
  lcd.setCursor(0, 1);
  lcd.print("LCD 16x2 Test");
}

void loop() {
  // Scroll text on the first line
  lcd.setCursor(0, 0);
  lcd.print("Hello, ESP32!   ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("LCD 16x2 Test  ");
  delay(1000);
}
