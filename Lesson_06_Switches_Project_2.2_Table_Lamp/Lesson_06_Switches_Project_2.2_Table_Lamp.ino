//піни для компонентів
const int buttonPin = 4; 
const int ledPin = 5;    

int ledState = LOW;         // Стан світлодіода (LOW - вимкнено, HIGH - увімкнено)
int lastButtonState = LOW;  // Попередній стан кнопки

void setup() {
  pinMode(buttonPin, INPUT); // Кнопка — це вхід
  pinMode(ledPin, OUTPUT);   // Світлодіод — це вихід
  
  // Початковий стан світлодіода (вимкнений)
  digitalWrite(ledPin, ledState);
}

void loop() {
  //поточний стан кнопки
  int currentButtonState = digitalRead(buttonPin);

  // Перевірити, чи змінився стан кнопки з LOW на HIGH при натисканні
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    // Змінити стан світлодіода на протилежний
    if (ledState == LOW) {
      ledState = HIGH;
    } else {
      ledState = LOW;
    }
    
    // Записати новий стан на пін світлодіода
    digitalWrite(ledPin, ledState);
    
    // Затримка для захисту від хибних спрацьовувань (брязкоту контактів)
    delay(50); 
  }

  // Запам'ятати поточний стан кнопки для наступного циклу
  lastButtonState = currentButtonState;
}