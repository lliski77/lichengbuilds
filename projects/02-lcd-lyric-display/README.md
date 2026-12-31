# 02 — 16×2 LCD Lyric Display

**Platform:** Arduino Uno · 16×2 character LCD  
**Environment:** Arduino IDE  
**Reference file:** [`lcd_lyrics.ino`](./lcd_lyrics.ino)

## Project overview

This build displays timed lines from “I Saw Your Face” by Malcolm Todd on a 16×2 LCD. The portfolio description and demonstration identify the Arduino Uno, LCD, and line-by-line timing as the core of the project.

## What is confirmed

- Arduino Uno and a 16×2 character LCD are identified in the portfolio.
- The display changes lines in time with the song.
- The original implementation was programmed in the Arduino IDE.

The source sketch and exact LCD wiring were not present in the repository. The pin map below is a common example for the Arduino `LiquidCrystal` library, not a verified copy of the original wiring.

## Reference implementation

The sketch uses a small cue table. Each cue has two 16-character display rows and a duration in milliseconds. Replace the example text with your own permitted text and tune the durations while the song plays. The reference archive deliberately does not reproduce the song lyrics or copy a lyric-video frame sequence.

## Example pin map

| LCD pin | Arduino Uno |
| --- | ---: |
| RS | 12 |
| Enable | 11 |
| D4, D5, D6, D7 | 5, 4, 3, 2 |
| RW | GND |
| VSS / VDD | GND / 5V |
| VO | Contrast potentiometer wiper |

Check the LCD module pin labels and the original breadboard before wiring. The backlight may need a current-limiting resistor depending on the module.

## Run it

1. Open `lcd_lyrics.ino` in Arduino IDE.
2. Confirm the LCD pin mapping and edit the constructor if needed.
3. Replace the placeholder cue text and durations.
4. Select Arduino Uno and the correct port, then upload.
5. Adjust each cue duration while comparing the display with the audio.

## What is reconstructed

The cue table, timing loop, and example wiring are reconstructed reference material. They are not the recovered original source or a claim that these exact placeholder lines appeared in the filmed version.