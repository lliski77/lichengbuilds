# 03 — LCD Dino Game

**Platform:** Arduino Uno · 16×2 LCD · analog joystick  
**Environment:** Arduino IDE  
**Reference file:** [`dino_game.ino`](./dino_game.ino)

## Project overview

A small Dino-style obstacle game built around a 16×2 LCD. The original portfolio description says the joystick makes the dinosaur jump and identifies the game loop, score, collision detection, and custom LCD characters as part of the build.

## What the footage and portfolio confirm

- The build uses an Arduino Uno and a 16×2 LCD.
- A joystick is used to trigger the jump.
- The project includes a score and obstacle collision behavior.
- The display uses custom characters for the game elements.

The actual source file and exact joystick pin assignment were not in the original repository. This reference sketch uses the LCD pin map shown in the LCD project and assumes the joystick's vertical axis is wired to A0. Adjust the threshold and pin if your module is wired differently.

## Example pin map — verify against the build

| Function | Arduino Uno |
| --- | ---: |
| LCD RS / Enable | 12 / 11 |
| LCD D4–D7 | 5, 4, 3, 2 |
| Joystick vertical axis | A0 |
| Optional restart button | D7 to GND |

The sketch uses `INPUT_PULLUP` for the optional restart button. The joystick direction varies by module orientation; if pushing the stick does not trigger a jump, change `JUMP_THRESHOLD` or reverse the comparison.

## Run it

1. Wire the LCD and joystick, then verify the actual connections.
2. Open `dino_game.ino` in Arduino IDE and select Arduino Uno.
3. Upload and move the joystick vertically to jump.
4. Press the optional restart button to restart after a collision.

## What is reconstructed

The game loop and sample controls are reconstructed reference code. They demonstrate the behavior described in the portfolio, not a recovered copy of the original program. The original video remains the primary record of the filmed build.