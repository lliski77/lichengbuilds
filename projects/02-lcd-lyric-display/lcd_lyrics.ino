/*
  16x2 LCD Lyric Display — documented reference implementation
  Reconstructed for this portfolio; not the original filmed-build sketch.

  Board: Arduino Uno
  Library: LiquidCrystal (included with the Arduino AVR core)

  Replace the sample cue text with text you have permission to display.
  Tune each duration against the audio. Each row must fit the 16-column LCD.
*/
#include <LiquidCrystal.h>

// Example pin map only. Verify against the actual LCD wiring.
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

struct Cue {
  const char *row1;
  const char *row2;
  unsigned long durationMs;
};

// Text is intentionally generic. Keep each row at 16 characters or fewer.
const Cue cues[] = {
  {"Your own text", "Cue number one", 2200},
  {"Replace this line", "Cue number two", 2600},
  {"Timed display", "Cue number three", 2400},
  {"Edit each cue", "to fit your song", 2800}
};
const size_t CUE_COUNT = sizeof(cues) / sizeof(cues[0]);
size_t currentCue = 0;
unsigned long cueStartedAt = 0;

void printPaddedRow(uint8_t row, const char *text) {
  lcd.setCursor(0, row);
  for (uint8_t i = 0; i < 16; i++) {
    char ch = text[i];
    if (ch == '\0') {
      while (i < 16) { lcd.print(' '); i++; }
      break;
    }
    lcd.print(ch);
  }
}

void showCue(size_t index) {
  printPaddedRow(0, cues[index].row1);
  printPaddedRow(1, cues[index].row2);
}

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  showCue(currentCue);
  cueStartedAt = millis();
}

void loop() {
  if (millis() - cueStartedAt >= cues[currentCue].durationMs) {
    currentCue = (currentCue + 1) % CUE_COUNT;
    showCue(currentCue);
    cueStartedAt = millis();
  }
}