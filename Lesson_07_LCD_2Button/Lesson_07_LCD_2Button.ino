#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int button1Pin = 18;
const int button2Pin = 19;

void setup() {
  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);

  // Ініціалізація I2C для ESP32 (SDA = 21, SCL = 22)
  Wire.begin(21, 22);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Home ESP32");
  lcd.setCursor(0, 1);
  lcd.print("Press Button...");
}

void loop() {
  int btn1State = digitalRead(button1Pin);
  int btn2State = digitalRead(button2Pin);

  // Оскільки використовується INPUT_PULLUP, LOW означає натискання
  if (btn1State == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Button 1 Pressed");
    lcd.setCursor(0, 1);
    lcd.print("Status: Alarm ON");
    delay(300); // Простий антидребізг
  } 
  else if (btn2State == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Button 2 Pressed");
    lcd.setCursor(0, 1);
    lcd.print("Status: Light ON");
    delay(300);
  }
}
