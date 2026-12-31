/*
  OLED Lyric Display — documented reference implementation
  Reconstructed for this portfolio; not the original filmed-build sketch.

  Board: ESP32
  Display assumption: 128x64 SSD1306 I2C OLED (often 0x3C)
  Libraries: Adafruit GFX, Adafruit SSD1306

  Replace the generic cue text with text you have permission to display.
  Tune the cue durations against your audio. Verify pins and display controller.
*/
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr int OLED_RESET = -1;
constexpr uint8_t OLED_ADDRESS = 0x3C;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

struct Cue {
  const char *text;
  uint32_t durationMs;
};

// Placeholder text only. Replace with your own licensed/authorized cues.
const Cue cues[] = {
  {"Your own text", 2200},
  {"A second line", 2600},
  {"Timed to audio", 2400},
  {"Edit these cues", 2800}
};
const size_t CUE_COUNT = sizeof(cues) / sizeof(cues[0]);
size_t cueIndex = 0;
uint32_t cueStartedAt = 0;

void drawCentered(const char *text, uint8_t textSize, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(textSize);
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  int x = max(0, (SCREEN_WIDTH - static_cast<int>(w)) / 2);
  display.setCursor(x, y);
  display.print(text);
}

void renderCue(size_t index) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(4, 3);
  display.print("OLED / TIMED DISPLAY");
  display.drawFastHLine(4, 15, 120, SSD1306_WHITE);

  // Short horizontal reveal gives the static text a modest transition.
  const char *line = cues[index].text;
  const size_t length = strlen(line);
  size_t visibleChars = 0;
  while (visibleChars <= length) {
    display.fillRect(0, 18, SCREEN_WIDTH, 45, SSD1306_BLACK);
    char partial[32] = {0};
    size_t count = min(visibleChars, sizeof(partial) - 1);
    memcpy(partial, line, count);
    drawCentered(partial, 2, 30);
    display.display();
    visibleChars++;
    delay(24);
  }
}

void setup() {
  Wire.begin(); // Standard ESP32 I2C defaults on many boards are GPIO 21/22.
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    while (true) delay(100);
  }
  display.clearDisplay();
  display.display();
  renderCue(cueIndex);
  cueStartedAt = millis();
}

void loop() {
  if (millis() - cueStartedAt >= cues[cueIndex].durationMs) {
    cueIndex = (cueIndex + 1) % CUE_COUNT;
    renderCue(cueIndex);
    cueStartedAt = millis();
  }
}