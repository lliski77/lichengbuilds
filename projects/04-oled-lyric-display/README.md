# OLED Lyric Display

**Hardware:** ESP32, 0.96-inch OLED  
**File:** [`oled_lyrics.ino`](./oled_lyrics.ino)

This reference sketch displays timed text on an OLED and reveals each cue one character at a time. The original sketch and exact display controller were not in the repository.

The code assumes a 128×64 SSD1306 I²C display at address `0x3C`. It uses the Adafruit GFX and Adafruit SSD1306 libraries. Some OLED modules use address `0x3D`, and not every module uses the same controller, so check yours before uploading.

## Setup

1. Install Adafruit GFX and Adafruit SSD1306 through the Arduino IDE Library Manager.
2. Check the OLED controller, address, and I²C pins.
3. Replace the sample cue text with text you have permission to use.
4. Adjust the cue durations and upload to your ESP32.

The cue text and timings are examples, not the original song text or timing table.
