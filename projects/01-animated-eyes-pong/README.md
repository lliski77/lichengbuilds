# Animated Eyes + Pong

**Hardware:** ESP32, 128×64 I²C OLED, joystick, push buttons  
**File:** [`animated_eyes_pong.ino`](./animated_eyes_pong.ino)

This reference sketch combines animated eyes and a simple Pong game on one OLED. Buttons switch modes and change the eye expression. The joystick moves the player's paddle.

The original sketch and exact wiring were not in the repository. This version is based on the portfolio demo, so the pin assignments and some behavior may differ from the filmed build.

## Setup

The sketch assumes a 128×64 SSD1306 OLED at I²C address `0x3C`. It uses the Adafruit GFX and Adafruit SSD1306 libraries. The example ESP32 pins are listed near the top of the sketch. Check them against your wiring before uploading.

Install both libraries through the Arduino IDE Library Manager, select your ESP32 board, and upload the sketch.

## Possible eye-library references

I compared the project with [playfultechnology/esp32-eyes](https://github.com/playfultechnology/esp32-eyes) and [luisllamasbinaburo/ESP32_Faces](https://github.com/luisllamasbinaburo/ESP32_Faces). They are possible references only; I have not confirmed that either was used in the original build. This sketch draws its own simple eyes and does not depend on either library.
