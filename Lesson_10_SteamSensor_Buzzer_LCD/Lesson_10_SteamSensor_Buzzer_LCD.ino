#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Призначення пінів
const int STEAM_SENSOR_PIN = 34; // Вхід ADC1
const int BUZZER_PIN = 18;       // Пін зуммера
const int WATER_THRESHOLD = 1200; // Поріг спрацьовування

// Змінні для неблокуючого звукового сигналу
unsigned long previousMillis = 0;
bool buzzerState = false;

void setup() {
  Serial.begin(115200);

  // Ініціалізація I2C на пінах ESP32 (SDA=21, SCL=22)
  Wire.begin(21, 22);
  
  lcd.init();
  lcd.backlight();
  
  pinMode(STEAM_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("ESP32 Dynamic Sys");
  delay(2000);
  lcd.clear();
}

void loop() {
  int sensorValue = analogRead(STEAM_SENSOR_PIN);
  
  // Вивід значення на перший рядок LCD
  lcd.setCursor(0, 0);
  lcd.print("Steam: ");
  lcd.print(sensorValue);
  lcd.print("    ");

  // Перевірка перевищення порогу
  if (sensorValue > WATER_THRESHOLD) {
    lcd.setCursor(0, 1);
    lcd.print("Status: WET!   ");

    // 1. Інтервал між сигналами (у мілісекундах)
    // При значеннях близько 1200 -> пауза 400 мс (повільно)
    // При значеннях близько 4000 -> пауза 40 мс (дуже часто)
    int beepInterval = map(sensorValue, WATER_THRESHOLD, 4000, 400, 40);
    beepInterval = constrain(beepInterval, 40, 400);

    // 2. Висота тону (в Герцах)
    // При значеннях близько 1200 -> 800 Гц (низький тон)
    // При значеннях близько 4000 -> 2500 Гц (високий, проникливий тон)
    int tonePitch = map(sensorValue, WATER_THRESHOLD, 4000, 800, 2500);
    tonePitch = constrain(tonePitch, 800, 2500);

    // Логіка перемикання звуку без зупинки циклу (millis)
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= beepInterval) {
      previousMillis = currentMillis;
      buzzerState = !buzzerState;

      if (buzzerState) {
        tone(BUZZER_PIN, tonePitch);
      } else {
        noTone(BUZZER_PIN);
      }
    }
  } else {
    // Якщо вологість нижче порогу — повністю вимикаємо звук
    noTone(BUZZER_PIN);
    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;

    lcd.setCursor(0, 1);
    lcd.print("Status: DRY    ");
  }

  delay(20); // Коротка затримка для стабільності АЦП
}