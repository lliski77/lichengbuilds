# 01 — Animated Eyes + Pong

**Platform:** ESP32 · 128×64 I²C OLED · joystick · push buttons  
**Environment:** Arduino IDE  
**Reference file:** [`animated_eyes_pong.ino`](./animated_eyes_pong.ino)

## Project overview

This project combines two modes on a small OLED display: animated eyes and a simple Pong-style game. The portfolio description says buttons change the eye behavior and switch into the game, while a joystick controls Pong.

## What the portfolio evidence confirms

- The filmed project is described as an ESP32 with a 0.96-inch OLED display.
- It shows animated eye states and a Pong game on the same display.
- Buttons are used to change the eye animation and switch modes; a joystick is used for the game.

The exact OLED driver, button pins, joystick pinout, and animation library used in the original build are not recorded in the repository. The sketch below is a self-contained reference implementation using the Adafruit SSD1306 library. It demonstrates the interaction pattern; it is not the original sketch or a copy of the animation package.

## Possible animation-library references

Two public projects are worth checking against the original video or any saved Arduino sketch:

- [playfultechnology/esp32-eyes](https://github.com/playfultechnology/esp32-eyes) — expressive eyes for an ESP32/OLED; its README documents an OLED implementation and joystick inputs.
- [luisllamasbinaburo/ESP32_Faces](https://github.com/luisllamasbinaburo/ESP32_Faces) — an ESP32 face/eye library with OLED adapters and animated expressions.

**Neither has been confirmed as the exact package from the filmed build.** The current reference sketch renders simple eye shapes itself so it can be inspected without adding either external library.

## Libraries

Install these through the Arduino IDE Library Manager:

- Adafruit GFX Library
- Adafruit SSD1306

## Example pin map — verify before upload

| Function | Example ESP32 pin |
| --- | ---: |
| OLED SDA / SCL | 21 / 22 |
| Eye-expression button | 32 |
| Mode button | 33 |
| Joystick X / Y | 34 / 35 |

These pins are configurable constants in the sketch. They are not claimed to match the original wiring. Many ESP32 boards use GPIO 21/22 for I²C by default, but board variants differ.

## Run it

1. Confirm that the OLED is a 128×64 SSD1306 I²C module and verify its I²C address (the sketch uses `0x3C`).
2. Check the pin map against your wiring and edit the constants if needed.
3. Install the two libraries above, select the correct ESP32 board and port, then upload the sketch.
4. Press the expression button to cycle the eye looks. Press the mode button to enter or leave Pong. Move the joystick to control the left paddle.

## What is reconstructed

The mode switch, button behavior, simple eye animation, and Pong logic are reference implementations written for this archive. They are not recovered source from the original build. The original filmed demonstration remains the authoritative record of the appearance and interaction of your project.