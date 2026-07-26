#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Ініціалізація дисплея за I2C адресою (0x27 або 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int soilPin = A1;   // Аналоговий вихід (AO) датчика вологості
const int relayPin = 7;   // Пін керування реле

// Поріг сухості ґрунту (від 0 до 1023). 
// Чим вище значення, тим сухіший ґрунт. 
const int dryThreshold = 600; 

void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Реле початково вимкнене

  // Запуск РК-дисплея
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("Auto Irrigation");
  lcd.setCursor(0, 1);
  lcd.print("Power: External 6V");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Зчитуємо значення з аналогового виводу AO
  int soilMoisture = analogRead(soilPin);

  // Вивід виміряного значення
  lcd.setCursor(0, 0);
  lcd.print("Soil Val: ");
  lcd.print(soilMoisture);
  lcd.print("    "); // Затираємо попередні цифри

  lcd.setCursor(0, 1);
  
  // Якщо значення перевищує поріг — ґрунт сухий, вмикаємо помпу
  if (soilMoisture > dryThreshold) {
    digitalWrite(relayPin, LOW); // Подаємо сигнал на реле (мотор отримує 6В)
    lcd.print("Pump: ON (Watering)");
  } else {
    digitalWrite(relayPin, HIGH);  // Вимикаємо реле
    lcd.print("Pump: OFF (Moist)");
  }

  delay(500); // Оновлення даних двічі на секунду
}
