# Licheng Builds — project source archive

This folder documents the five electronics and computer-vision projects featured on the portfolio website.

## Original source vs. reference code

The public portfolio contained demonstration videos, posters, and descriptions, but did not contain the original Arduino sketches or Python scripts. The files in this archive are **reconstructed reference implementations**, written from the documented project behavior and visible setup evidence. They are not represented as the exact files used in the original builds.

The original project videos remain the primary evidence of what was demonstrated. Each project README separates what is confirmed from what is assumed for the reference implementation. Pin assignments are examples and should be checked against the actual wiring before uploading.

## Projects

| Project | Contents | Main tools |
| --- | --- | --- |
| [01 — Animated Eyes + Pong](./01-animated-eyes-pong/) | `animated_eyes_pong.ino` | ESP32, SSD1306 OLED, Arduino IDE |
| [02 — LCD Lyric Display](./02-lcd-lyric-display/) | `lcd_lyrics.ino` | Arduino Uno, 16×2 LCD |
| [03 — LCD Dino Game](./03-lcd-dino-game/) | `dino_game.ino` | Arduino Uno, 16×2 LCD, joystick |
| [04 — OLED Lyric Display](./04-oled-lyric-display/) | `oled_lyrics.ino` | ESP32, 0.96-inch OLED |
| [05 — LED Hand Tracking](./05-led-hand-tracking/) | `hand_tracking.py`, `arduino_led_receiver.ino` | Python, OpenCV, MediaPipe, pySerial, Arduino Uno |

## Attribution and media

- Animated Eyes was compared with [playfultechnology/esp32-eyes](https://github.com/playfultechnology/esp32-eyes) and [luisllamasbinaburo/ESP32_Faces](https://github.com/luisllamasbinaburo/ESP32_Faces). These are plausible references, not a verified identification of the exact package used in the filmed build. Their code is not copied into this archive.
- The hand-tracking reference follows the architecture visible in the portfolio footage: webcam capture, MediaPipe hand landmarks, finger counting, serial communication, and LED output. The original YouTube tutorial was not identified.
- Lyric projects use placeholder cue text. No song lyrics or extracted TikTok frames are redistributed in the reference code.
- Preserve the existing `assets/videos/` and `assets/posters/` folders when updating this site.

Read each project README before using its code. These sketches have not been bench-tested on the original hardware.
