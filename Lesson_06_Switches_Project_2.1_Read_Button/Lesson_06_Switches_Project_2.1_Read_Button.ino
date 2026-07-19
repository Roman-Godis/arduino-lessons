// пін до якого підключено кнопку
const int buttonPin = 4; 

void setup() {
  // пін кнопки як вхід (INPUT)
  pinMode(buttonPin, INPUT);
  
  // зв'язок із комп'ютером на швидкості 9600 бод
  Serial.begin(9600);
}

void loop() {
  // цифрове значення з кнопки (HIGH або LOW)
  int buttonState = digitalRead(buttonPin);
  
  // Ввести текст та значення у Монітор порту
  Serial.print("Стан кнопки: ");
  Serial.println(buttonState);
  
  // затримка 
  delay(150);
}