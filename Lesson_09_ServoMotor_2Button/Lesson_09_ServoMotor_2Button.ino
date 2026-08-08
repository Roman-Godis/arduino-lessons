#include <ESP32Servo.h>

const int BUTTON_OPEN_PIN  = 16; // Кнопка 1 - Відчинити
const int BUTTON_CLOSE_PIN = 17; // Кнопка 2 - Зачинити
const int SERVO_PIN        = 18; // Сервопривід

Servo doorServo;

const int ANGLE_CLOSED = 0;   // Кут зачинено (0°)
const int ANGLE_OPEN   = 90;  // Кут відчинено (90°)

// Для Active-LOW ненатиснута кнопка за замовчуванням має стан HIGH
bool lastBtn1State = HIGH;
bool lastBtn2State = HIGH;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== Скетч сервоприводу (Active-LOW) ===");

  // Вмикаємо внутрішнє підтягування до VCC
  pinMode(BUTTON_OPEN_PIN, INPUT_PULLUP);
  pinMode(BUTTON_CLOSE_PIN, INPUT_PULLUP);

  doorServo.attach(SERVO_PIN);
  doorServo.write(ANGLE_CLOSED);
  Serial.println("Сервопривід встановлено в 0°");
}

void loop() {
  bool currentBtn1 = digitalRead(BUTTON_OPEN_PIN);
  bool currentBtn2 = digitalRead(BUTTON_CLOSE_PIN);

  // Спрацьовує ТІЛЬКИ в момент натискання Кнопки 1 (перехід з HIGH в LOW)
  if (currentBtn1 == LOW && lastBtn1State == HIGH) {
    Serial.println("-> Натиснуто Кнопку 1: Відчиняємо (90°)");
    doorServo.write(ANGLE_OPEN);
    delay(200); // Захист від брязкоту контактів
  }

  // Спрацьовує ТІЛЬКИ в момент натискання Кнопки 2 (перехід з HIGH в LOW)
  if (currentBtn2 == LOW && lastBtn2State == HIGH) {
    Serial.println("-> Натиснуто Кнопку 2: Зачиняємо (0°)");
    doorServo.write(ANGLE_CLOSED);
    delay(200); // Захист від брязкоту контактів
  }

  lastBtn1State = currentBtn1;
  lastBtn2State = currentBtn2;

  delay(20);
}