/*
  LCD Dino Game — documented reference implementation
  Reconstructed for this portfolio; not the original filmed-build sketch.

  Board: Arduino Uno
  Display: 16x2 HD44780-compatible LCD
  Controls: analog joystick Y axis + optional restart button
  Library: LiquidCrystal

  Verify the sample pin map before uploading. Joystick direction varies.
*/
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
constexpr int JOYSTICK_Y = A0;
constexpr int RESTART_BUTTON = 7; // Optional button wired between D7 and GND
constexpr int JUMP_THRESHOLD = 720; // Change to < 300 if your joystick is inverted
constexpr unsigned long FRAME_MS = 230;
constexpr unsigned long JUMP_MS = 560;

byte dinoChar[8] = {
  B00111, B00101, B00111, B10110,
  B11111, B01110, B01010, B01010
};
byte cactusChar[8] = {
  B00100, B00101, B10101, B10101,
  B11111, B00100, B00100, B00100
};

int obstacleX = 15;
int score = 0;
bool jumping = false;
bool gameOver = false;
unsigned long jumpStartedAt = 0;
unsigned long lastFrameAt = 0;

void printScore() {
  // Keep the left side of the top row free for the jumping dinosaur.
  lcd.setCursor(10, 0);
  lcd.print("S:");
  lcd.print(score);
  lcd.print("   ");
}

void renderFrame() {
  // Clear only the two rows, then redraw the tiny scene.
  for (int col = 0; col < 16; col++) {
    lcd.setCursor(col, 0); lcd.print(' ');
    lcd.setCursor(col, 1); lcd.print(' ');
  }
  printScore();

  if (jumping) {
    lcd.setCursor(1, 0);
    lcd.write(byte(0));
  } else {
    lcd.setCursor(1, 1);
    lcd.write(byte(0));
  }
  lcd.setCursor(obstacleX, 1);
  lcd.write(byte(1));
}

void restartGame() {
  obstacleX = 15;
  score = 0;
  jumping = false;
  gameOver = false;
  lastFrameAt = millis();
  lcd.clear();
  renderFrame();
}

void setup() {
  lcd.begin(16, 2);
  lcd.createChar(0, dinoChar);
  lcd.createChar(1, cactusChar);
  pinMode(RESTART_BUTTON, INPUT_PULLUP);
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("LCD Dino Game");
  lcd.setCursor(0, 1); lcd.print("Move stick up!");
  delay(1100);
  restartGame();
}

void loop() {
  if (gameOver) {
    lcd.setCursor(0, 0); lcd.print("Game over       ");
    lcd.setCursor(0, 1); lcd.print("Score: ");
    lcd.print(score);
    lcd.print("  Restart D7");
    if (digitalRead(RESTART_BUTTON) == LOW) {
      delay(25);
      if (digitalRead(RESTART_BUTTON) == LOW) restartGame();
    }
    return;
  }

  int stickY = analogRead(JOYSTICK_Y);
  if (!jumping && stickY > JUMP_THRESHOLD) {
    jumping = true;
    jumpStartedAt = millis();
  }
  if (jumping && millis() - jumpStartedAt >= JUMP_MS) jumping = false;

  if (millis() - lastFrameAt >= FRAME_MS) {
    lastFrameAt = millis();
    obstacleX--;
    if (obstacleX < 0) {
      obstacleX = 15;
      score++;
    }
    // Collision at the player's column if the dinosaur is still on the floor.
    if (obstacleX == 1 && !jumping) {
      gameOver = true;
    }
    renderFrame();
  }
}