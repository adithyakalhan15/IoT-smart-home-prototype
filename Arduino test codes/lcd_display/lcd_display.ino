#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set the I2C address and LCD size
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.begin(16, 2);     // 👈 Add the correct arguments here
  lcd.backlight();
  lcd.print("Hello, Adithya!");
}

void loop() {
  lcd.setCursor(0, 1);
  lcd.print(millis() / 1000);
  delay(1000);
}
