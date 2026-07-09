const int ledPin = 5; // Використовуємо IO 5

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  for (int value = 0; value <= 255; value++) {
    analogWrite(ledPin, value);
    delay(5);
  }
  for (int value = 255; value >= 0; value--) {
    analogWrite(ledPin, value);
    delay(5);
  }
}