/* Project Arduino Nano, PWM */
int ledPin = 5; // Задамо LED pin як D5

void setup () {
  pinMode (ledPin, OUTPUT); // ініціалізуємо led pin як вихід.
}

void loop () {
  for (int value = 0; value < 255; value = value + 1) {
    analogWrite (ledPin, value); // LED світить по градаціях
    delay (5); // затримка 5MS
  }
  for (int value = 255; value > 0; value = value - 1) {
    analogWrite (ledPin, value); // LED згасає по градаціях
    delay (5); // затримка 5MS  
  }
}