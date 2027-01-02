# 16×2 LCD Lyric Display

**Hardware:** Arduino Uno, 16×2 character LCD  
**File:** [`lcd_lyrics.ino`](./lcd_lyrics.ino)

The original project displayed timed lines on an LCD. The original sketch was not in the repository, so this is a small reference version using the Arduino `LiquidCrystal` library.

The code cycles through a table of two-line cues. The text and timings are examples; replace them with text you have permission to use and adjust the durations while testing with your audio.

## Example wiring

| LCD | Arduino Uno |
| --- | --- |
| RS | 12 |
| Enable | 11 |
| D4–D7 | 5, 4, 3, 2 |
| RW | GND |
| VSS / VDD | GND / 5V |
| VO | Contrast potentiometer wiper |

This is a common `LiquidCrystal` pin map, not a confirmed record of the original wiring. Check your LCD labels and breadboard before connecting it.

Open the sketch in Arduino IDE, confirm the pin map, edit the cue table, and upload it to the Uno.
