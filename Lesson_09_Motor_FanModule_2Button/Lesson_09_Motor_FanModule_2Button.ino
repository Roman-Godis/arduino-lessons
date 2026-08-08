// Призначення пінів напряму на ESP32
const int BUTTON_POWER_PIN = 16; // Кнопка 1 — Увімкнути / Вимкнути
const int BUTTON_SPEED_PIN = 17; // Кнопка 2 — Зміна швидкості
const int FAN_PIN          = 18; // Сигнал IN+ вентилятора (ШІМ)

// Рівні ШІМ (PWM) для 3 швидкостей (діапазон 0–255)
const int SPEED_1 = 90;   // Швидкість 1 (~35%)
const int SPEED_2 = 175;  // Швидкість 2 (~70%)
const int SPEED_3 = 255;  // Швидкість 3 (100%)

bool fanOn = false;
int currentSpeedLevel = 1;

// Для кнопок KeyStudio ненатиснутий стан = HIGH
bool lastPowerState = HIGH;
bool lastSpeedState = HIGH;

void updateFan() {
  if (!fanOn) {
    analogWrite(FAN_PIN, 0); // Зупинка мотора
    Serial.println("[ВЕНТИЛЯТОР]: ВИМКНЕНО");
  } else {
    int pwmValue = SPEED_1;
    if (currentSpeedLevel == 2) pwmValue = SPEED_2;
    if (currentSpeedLevel == 3) pwmValue = SPEED_3;

    analogWrite(FAN_PIN, pwmValue);
    Serial.print("[ВЕНТИЛЯТОР]: УВІМКНЕНО | Рівень швидкості: ");
    Serial.print(currentSpeedLevel);
    Serial.print(" (ШІМ: ");
    Serial.print(pwmValue);
    Serial.println("/255)");
  }
}

void setup() {
  // Примусово вимикаємо вивід вентилятора до запуску системи
  pinMode(FAN_PIN, OUTPUT);
  analogWrite(FAN_PIN, 0);

  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== Пряме керування вентилятором (ESP32 GPIO 16, 17, 18) ===");

  // Підтяжка INPUT_PULLUP для стабільного зчитування Active-LOW кнопок
  pinMode(BUTTON_POWER_PIN, INPUT_PULLUP);
  pinMode(BUTTON_SPEED_PIN, INPUT_PULLUP);

  updateFan();
}

void loop() {
  bool powerState = digitalRead(BUTTON_POWER_PIN);
  bool speedState = digitalRead(BUTTON_SPEED_PIN);

  // Натискання Кнопки 1: Увімкнення / Вимкнення (перехід з HIGH у LOW)
  if (powerState == LOW && lastPowerState == HIGH) {
    fanOn = !fanOn;
    updateFan();
    delay(200); // Захист від брязкоту контактів (debounce)
  }
  lastPowerState = powerState;

  // Натискання Кнопки 2: Перемикання швидкості (1 -> 2 -> 3 -> 1)
  if (speedState == LOW && lastSpeedState == HIGH) {
    if (fanOn) {
      currentSpeedLevel++;
      if (currentSpeedLevel > 3) {
        currentSpeedLevel = 1;
      }
      updateFan();
    } else {
      Serial.println("[ІНФО]: Спочатку увімкніть вентилятор Кнопкою 1.");
    }
    delay(200); // Захист від брязкоту контактів (debounce)
  }
  lastSpeedState = speedState;

  delay(20);
}