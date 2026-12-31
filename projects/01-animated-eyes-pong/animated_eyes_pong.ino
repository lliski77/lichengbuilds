/*
  Animated Eyes + Pong — documented reference implementation

  IMPORTANT:
  - This is reconstructed reference code, not the original sketch from the video.
  - Verify every pin against your actual wiring before uploading.
  - Display: 128x64 SSD1306 I2C OLED (address commonly 0x3C).

  Libraries: Adafruit GFX, Adafruit SSD1306
*/
#include <Wire.h>
#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

constexpr int SCREEN_W = 128;
constexpr int SCREEN_H = 64;
constexpr int OLED_RESET = -1;
Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, OLED_RESET);

// Example ESP32 pins only. Change these to match your build.
constexpr int PIN_BUTTON_EXPRESSION = 32;
constexpr int PIN_BUTTON_MODE = 33;
constexpr int PIN_JOYSTICK_X = 34;
constexpr int PIN_JOYSTICK_Y = 35;

constexpr unsigned long FRAME_MS = 28;
constexpr float BALL_SPEED_X = 1.65f;
constexpr float BALL_SPEED_Y = 1.15f;

enum DisplayMode { EYES_MODE, PONG_MODE };
DisplayMode mode = EYES_MODE;
uint8_t expression = 0;
bool lastExpressionButton = HIGH;
bool lastModeButton = HIGH;
unsigned long lastFrame = 0;

// Pong state
float ballX = 64.0f, ballY = 32.0f;
float ballVX = BALL_SPEED_X, ballVY = BALL_SPEED_Y;
int playerY = 25;
int computerY = 25;
int playerScore = 0, computerScore = 0;

bool pressedEdge(int pin, bool &lastState) {
  bool current = digitalRead(pin);
  bool pressed = (lastState == HIGH && current == LOW);
  lastState = current;
  if (pressed) delay(18); // small contact debounce
  return pressed;
}

void drawEyePair() {
  display.clearDisplay();
  const int leftX = 25, rightX = 73, eyeY = 21;
  const unsigned long phase = millis() / 1000;
  const bool blink = (millis() % 4300) < 125;
  int lookX = (static_cast<int>(phase % 5) - 2) * 2;
  int eyeH = blink ? 3 : 25;
  int radius = (expression == 1) ? 8 : 6;

  if (expression == 2) { lookX = -4; }
  if (expression == 3) { lookX = 4; }
  if (expression == 4) { eyeH = blink ? 3 : 17; }

  display.fillRoundRect(leftX, eyeY + (25 - eyeH) / 2, 29, eyeH, radius, SSD1306_WHITE);
  display.fillRoundRect(rightX, eyeY + (25 - eyeH) / 2, 29, eyeH, radius, SSD1306_WHITE);

  if (!blink && eyeH > 8) {
    int pupilY = eyeY + 12 + ((millis() / 900) % 3 == 0 ? -1 : 1);
    display.fillCircle(leftX + 15 + lookX, pupilY, 5, SSD1306_BLACK);
    display.fillCircle(rightX + 15 + lookX, pupilY, 5, SSD1306_BLACK);
  }

  // Small expression label makes the button action visible during testing.
  const char *labels[] = {"hello", "happy", "look left", "look right", "sleepy"};
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(43, 54);
  display.print(labels[expression % 5]);
  display.display();
}

void resetBall(int direction) {
  ballX = SCREEN_W / 2.0f;
  ballY = SCREEN_H / 2.0f;
  ballVX = BALL_SPEED_X * direction;
  ballVY = (random(0, 2) == 0 ? -1.0f : 1.0f) * BALL_SPEED_Y;
}

void updatePong() {
  // Joystick vertical axis controls the player paddle. Reverse the mapping if
  // your joystick moves the paddle in the opposite direction.
  int rawY = analogRead(PIN_JOYSTICK_Y);
  playerY = map(rawY, 0, 4095, 2, SCREEN_H - 18);
  playerY = constrain(playerY, 2, SCREEN_H - 18);

  // Simple computer opponent follows the ball with a small amount of lag.
  int targetY = static_cast<int>(ballY) - 7;
  if (computerY < targetY) computerY += 1;
  if (computerY > targetY) computerY -= 1;
  computerY = constrain(computerY, 2, SCREEN_H - 18);

  ballX += ballVX;
  ballY += ballVY;
  if (ballY <= 3 || ballY >= SCREEN_H - 4) ballVY *= -1.0f;

  // Player paddle at x=7, computer paddle at x=118.
  if (ballVX < 0 && ballX <= 11 && ballY >= playerY - 2 && ballY <= playerY + 18) {
    ballVX = fabs(ballVX);
    ballVY += (ballY - (playerY + 8)) * 0.035f;
  }
  if (ballVX > 0 && ballX >= 115 && ballY >= computerY - 2 && ballY <= computerY + 18) {
    ballVX = -fabs(ballVX);
  }

  if (ballX < -2) {
    computerScore++;
    resetBall(1);
  } else if (ballX > SCREEN_W + 2) {
    playerScore++;
    resetBall(-1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(46, 0);
  display.print(playerScore);
  display.print(" : ");
  display.print(computerScore);
  for (int y = 10; y < SCREEN_H; y += 8) display.drawFastVLine(63, y, 3, SSD1306_WHITE);
  display.fillRect(5, playerY, 3, 16, SSD1306_WHITE);
  display.fillRect(120, computerY, 3, 16, SSD1306_WHITE);
  display.fillCircle(static_cast<int>(ballX), static_cast<int>(ballY), 2, SSD1306_WHITE);
  display.display();
}

void setup() {
  pinMode(PIN_BUTTON_EXPRESSION, INPUT_PULLUP);
  pinMode(PIN_BUTTON_MODE, INPUT_PULLUP);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true) delay(100);
  }
  display.clearDisplay();
  display.display();
  randomSeed(analogRead(PIN_JOYSTICK_X));
  resetBall(1);
}

void loop() {
  if (pressedEdge(PIN_BUTTON_MODE, lastModeButton)) {
    mode = (mode == EYES_MODE) ? PONG_MODE : EYES_MODE;
  }
  if (mode == EYES_MODE && pressedEdge(PIN_BUTTON_EXPRESSION, lastExpressionButton)) {
    expression = (expression + 1) % 5;
  }
  if (millis() - lastFrame >= FRAME_MS) {
    lastFrame = millis();
    if (mode == EYES_MODE) drawEyePair();
    else updatePong();
  }
}