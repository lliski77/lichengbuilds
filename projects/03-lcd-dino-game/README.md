# LCD Dino Game

**Hardware:** Arduino Uno, 16×2 LCD, analog joystick  
**File:** [`dino_game.ino`](./dino_game.ino)

This reference sketch recreates the basic idea shown in the project demo: a dinosaur jumps over an obstacle, the score increases when an obstacle passes, and the game ends on a collision.

The original source file was not available. The sketch uses the same example LCD pin map as the lyric display, with the joystick Y axis on A0. It also includes an optional restart button on D7.

## Before uploading

- Check the LCD wiring and pin map.
- Make sure the joystick Y output is connected to A0.
- The joystick direction depends on the module. Change `JUMP_THRESHOLD` if pushing the stick does not trigger a jump.
- The restart button uses `INPUT_PULLUP` and connects D7 to GND.

Open `dino_game.ino` in Arduino IDE, select Arduino Uno, and upload. This is reference code, not the original program used in the video.
