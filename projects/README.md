# Project code

This folder has reference code for the five projects shown on my portfolio.

The original Arduino sketches and Python script were not in the repository, so I recreated these examples from the project descriptions and available videos. They show one way to build the same basic features, but they are not the exact code from the filmed projects. The videos are the best record of the original builds.

| Project | Files | Main hardware / tools |
| --- | --- | --- |
| [Animated Eyes + Pong](./01-animated-eyes-pong/) | `animated_eyes_pong.ino` | ESP32, SSD1306 OLED |
| [LCD Lyric Display](./02-lcd-lyric-display/) | `lcd_lyrics.ino` | Arduino Uno, 16×2 LCD |
| [LCD Dino Game](./03-lcd-dino-game/) | `dino_game.ino` | Arduino Uno, LCD, joystick |
| [OLED Lyric Display](./04-oled-lyric-display/) | `oled_lyrics.ino` | ESP32, OLED |
| [LED Hand Tracking](./05-led-hand-tracking/) | `hand_tracking.py`, `arduino_led_receiver.ino` | Python, OpenCV, MediaPipe, Arduino Uno |

## Notes

- The Animated Eyes sketch uses the Adafruit SSD1306 library. The two eye-library links in its README are possible references, not confirmed sources for the original build.
- The hand-tracking script uses webcam input, MediaPipe landmarks, and serial communication with the Arduino. The exact tutorial used for the original project has not been identified.
- The lyric sketches use placeholder text, not the original song lyrics.
- Check each README and the pin assignments before trying a sketch. None of these reference sketches has been tested on the original hardware.
