#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_G5  784 // Висока соль (G)

const int buzzerPin = 4; // Пін, до якого підключено зумер

// Ноти мелодії по порядку
int melody[] = {
  NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_C5, NOTE_B4,       // Фраза 1
  NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_D5, NOTE_C5,       // Фраза 2
  NOTE_G4, NOTE_G4, NOTE_G5, NOTE_E5, NOTE_C5, NOTE_B4, NOTE_A4, // Фраза 3
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_C5        // Фраза 4
};

// Тривалість нот: 4 = четвертна нота, 8 = восьма нота, 2 = половинна нота
int noteDurations[] = {
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2
};

void setup() {
  // Проходимося циклом по всіх 25 нотах мелодії
  for (int thisNote = 0; thisNote < 25; thisNote++) {

    // Обчислюємо тривалість ноти в мілісекундах (наприклад, 1000мс / 4 = 250мс)
    int noteDuration = 1000 / noteDurations[thisNote];
    
    // Генеруємо тональність на визначеному піні
    tone(buzzerPin, melody[thisNote], noteDuration);

    // Щоб ноти не зливалися, робимо невелику паузу між ними.
    // Тривалість ноти + 30%:
    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    
    // Зупиняємо генерацію звуку перед наступною нотою
    noTone(buzzerPin);
  }
}

void loop() {
  // Залишаємо порожнім, щоб мелодія програлася лише один раз при запуску!
}