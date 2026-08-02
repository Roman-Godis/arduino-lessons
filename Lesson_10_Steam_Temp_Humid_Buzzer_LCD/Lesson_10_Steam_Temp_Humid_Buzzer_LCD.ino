#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// Призначення піна та типу DHT
#define DHTPIN 19
#define DHTTYPE DHT11

// Налаштування екрана I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Об'єкт DHT
DHT dht(DHTPIN, DHTTYPE);

// Призначення решти пінів
const int STEAM_SENSOR_PIN = 34; // Аналоговий вхід ADC1
const int BUZZER_PIN = 18;       // Пін зуммера
const int WATER_THRESHOLD = 1200; // Поріг для датчика пари

// Перемінні для неблокуючої роботи (millis)
unsigned long previousBuzzerMillis = 0;
unsigned long previousDhtMillis = 0;
const long dhtInterval = 2000; // Зчитування DHT11 кожні 2 секунди

bool buzzerState = false;
float temp = 0.0;
float hum = 0.0;

void setup() {
  Serial.begin(115200);

  // Ініціалізація шини I2C
  Wire.begin(21, 22);

  // Ініціалізація дисплея та DHT
  lcd.init();
  lcd.backlight();
  dht.begin();

  pinMode(STEAM_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Привітання
  lcd.setCursor(0, 0);
  lcd.print("Smart Weather");
  lcd.setCursor(0, 1);
  lcd.print("Station Init...");
  delay(2000);
  lcd.clear();
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. Неблокуюче зчитування DHT11 (кожні 2000 мс)
  if (currentMillis - previousDhtMillis >= dhtInterval) {
    previousDhtMillis = currentMillis;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    // Перевірка коректності прочитаних даних
    if (!isnan(h) && !isnan(t)) {
      hum = h;
      temp = t;
    }
  }

  // 2. Зчитування датчика пари
  int sensorValue = analogRead(STEAM_SENSOR_PIN);

  // 3. Вивід на LCD-дисплей
  // Рядок 0: Температура та вологість повітря
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print((int)temp);
  lcd.print((char)223); // Символ градуса °
  lcd.print("C H:");
  lcd.print((int)hum);
  lcd.print("%   ");

  // Рядок 1: Датчик пари та статус
  lcd.setCursor(0, 1);
  lcd.print("S:");
  lcd.print(sensorValue);
  lcd.print(" ");

  if (sensorValue > WATER_THRESHOLD) {
    lcd.print("WET!   ");
  } else {
    lcd.print("DRY    ");
  }

  // 4. Динамічна робота зуммера при виявленні пари/води
  if (sensorValue > WATER_THRESHOLD) {
    // Частота пищання (інтервал)
    int beepInterval = map(sensorValue, WATER_THRESHOLD, 4000, 400, 40);
    beepInterval = constrain(beepInterval, 40, 400);

    // Тональність звуку
    int tonePitch = map(sensorValue, WATER_THRESHOLD, 4000, 800, 2500);
    tonePitch = constrain(tonePitch, 800, 2500);

    if (currentMillis - previousBuzzerMillis >= beepInterval) {
      previousBuzzerMillis = currentMillis;
      buzzerState = !buzzerState;

      if (buzzerState) {
        tone(BUZZER_PIN, tonePitch);
      } else {
        noTone(BUZZER_PIN);
      }
    }
  } else {
    noTone(BUZZER_PIN);
    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;
  }

  delay(20); // Затримка для стабільності
}