/* 
  Project 3.1: Зуммер
*/

int tonepin = 4; // Пасивний зумер підключено до цифрового піна D3

void setup() {
  pinMode(tonepin, OUTPUT); // Встановлюємо пін як вихід (вихідний сигнал)
}

void loop() {
  // Цикл для виведення звуку першої (вищої) частоти
  for (int i = 0; i < 80; i++) {
    digitalWrite(tonepin, HIGH);
    delay(1); // Затримка 1 мс (звуковий імпульс)
    digitalWrite(tonepin, LOW);
    delay(1); // Затримка 1 мс (пауза імпульсу)
  }
  
  // Цикл для виведення звуку другої (нижчої) частоти
  for (int i = 0; i < 100; i++) {
    digitalWrite(tonepin, HIGH);
    delay(2); // Затримка 2 мс
    digitalWrite(tonepin, LOW);
    delay(2); // Затримка 2 мс
  }
}
