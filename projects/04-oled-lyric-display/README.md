# 04 — OLED Lyric Display

**Platform:** ESP32 · 0.96-inch OLED  
**Environment:** Arduino IDE  
**Reference file:** [`oled_lyrics.ino`](./oled_lyrics.ino)

## Project overview

A compact OLED lyric display with timed text and simple transitions. The original portfolio describes the display as an ESP32 and 0.96-inch OLED showing timed lines from “Damned” by Miguel, with small text animations between lines.

## What is confirmed

- The filmed build is described as an ESP32 with a 0.96-inch OLED.
- Text is timed to the song and transitions between displayed lines.
- The original project was programmed in Arduino IDE.

The original Arduino sketch and exact display controller were not in the public repository. This reference assumes a 128×64 SSD1306 I²C module and uses Adafruit's SSD1306/GFX libraries. Check the rear of your OLED module and actual wiring before upload.

## Libraries

Install through Arduino IDE Library Manager:

- Adafruit GFX Library
- Adafruit SSD1306

## Example wiring — verify first

| OLED | Example ESP32 pin |
| --- | ---: |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | 3.3V (check module spec) |
| GND | GND |

The sketch assumes I²C address `0x3C`. Some modules use `0x3D`.

## Run it

1. Confirm that the module is SSD1306 128×64 I²C and verify its voltage requirements.
2. Install Adafruit GFX and Adafruit SSD1306.
3. Edit the display address and I²C pins if necessary.
4. Replace the generic cue text with material you have permission to use, and tune each cue duration to the audio.
5. Upload to the correct ESP32 board.

## What is reconstructed

The cue list, text layout, scroll-in effect, and sample I²C configuration are reconstructed reference code. They are not the original timing table or a recreation of the lyric-video frames. The original video is retained on the portfolio as the demonstration of the filmed project.