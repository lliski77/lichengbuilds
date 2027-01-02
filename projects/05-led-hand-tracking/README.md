# LED Hand Tracking

**Hardware:** Mac laptop, webcam, Arduino Uno, five LEDs  
**Software:** Python, OpenCV, MediaPipe, pySerial  
**Files:** [`hand_tracking.py`](./hand_tracking.py), [`arduino_led_receiver.ino`](./arduino_led_receiver.ino)

The laptop uses a webcam to detect a hand and count raised fingers. Python sends the count to the Arduino over USB serial, and the Arduino lights the matching number of LEDs.

The original Python and Arduino files were not in the repository. These are reference versions based on the project description and footage, not recovered copies of the original code or a tutorial.

## Setup

Use Python 3.10 or 3.11 and install the packages:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
```

Connect the Uno and find its serial port. On macOS, this command lists available ports:

```bash
ls /dev/cu.*
```

Change `SERIAL_PORT` in `hand_tracking.py`, or set the `ARDUINO_PORT` environment variable. Upload the Arduino sketch first, then run:

```bash
python hand_tracking.py
```

The Arduino example uses pins D2–D6 for the LEDs. Each LED needs a suitable series resistor. The Python and Arduino baud rates must match (9600 by default).

## How it works

1. OpenCV reads and mirrors the webcam image.
2. MediaPipe finds hand landmarks.
3. The script estimates the number of raised fingers from their positions.
4. pySerial sends the count to the Uno.
5. The Arduino turns on that many LEDs.

The finger counter is a simple position-based check. Hand angle, blocked fingers, and camera orientation can affect the result.

## Possible tutorial matches

These tutorials cover a similar setup, but I have not confirmed which one, if either, was used for the original build:

- [Plasma Science — Hand Gestures with Arduino, Python, and OpenCV](https://www.youtube.com/watch?v=bCZAQp90PB0)
- [HP Projects — Controlling LEDs with MediaPipe, OpenCV, and Arduino](https://www.youtube.com/watch?v=lcMMxX07LsM)

Treat these as leads, not confirmed attribution.
