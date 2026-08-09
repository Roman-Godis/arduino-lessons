#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define MQ2_DO_PIN 19
#define LCD_I2C_ADDRESS 0x27

LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, 16, 2);

void setup() {
  pinMode(MQ2_DO_PIN, INPUT);
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Використовуємо латиницю
  lcd.setCursor(0, 0);
  lcd.print("MQ-2 Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Warming up...");
  
  delay(3000); 
  lcd.clear();
}

void loop() {
  int gasDetected = digitalRead(MQ2_DO_PIN);

  lcd.setCursor(0, 0);
  lcd.print("Gas Monitoring ");

  lcd.setCursor(0, 1);
  if (gasDetected == LOW) {
    lcd.print("STATUS: ALARM! "); 
  } else {
    lcd.print("STATUS: NORMAL ");
  }

  delay(500);
}