# 05 — LED Hand Tracking

**Platform:** Mac laptop + webcam · Arduino Uno · five LEDs  
**Software:** Python · OpenCV · MediaPipe · pySerial · VS Code / terminal  
**Files:** [`hand_tracking.py`](./hand_tracking.py) and [`arduino_led_receiver.ino`](./arduino_led_receiver.ino)

## Project overview

The laptop detects a hand through the webcam, counts the raised fingers, and sends that count to an Arduino over USB serial. The Arduino lights the matching number of LEDs. This connects a computer-vision pipeline to a physical output.

## Evidence from the existing portfolio

The original project description identifies OpenCV, MediaPipe, Python, Arduino Uno, and real-time LED control. The poster image also visibly shows VS Code, a Python script importing `cv2`, `mediapipe`, `serial`, and `time`, a serial port configured at 9600 baud, and five LEDs on a breadboard.

The exact YouTube tutorial and original `.py` / `.ino` files were not available in the repository, so this archive does not claim to have recovered them. The code below documents a clean version of the architecture shown in the footage.

### Possible tutorial matches — not confirmed

I found two tutorials whose descriptions overlap closely with this build:

- [Plasma Science — “Magic! Control 5 LEDs with Hand Gestures | Arduino + Python & OpenCV Tutorial”](https://www.youtube.com/watch?v=bCZAQp90PB0) (published January 28, 2026). Its description names an Arduino Uno, Python, OpenCV, MediaPipe, and five LEDs.
- [HP Projects — “How to Control LEDs with Hand Gestures Using Mediapipe, OpenCV, and Arduino”](https://www.youtube.com/watch?v=lcMMxX07LsM) (published October 23, 2024). Its description covers the same general hand-count-to-LED workflow.

These are search leads, not confirmed attribution. I cannot identify which tutorial you followed from the poster and written description alone. Compare their code layout and wiring with what you remember before adding a creator credit to the public portfolio.

## Software setup

Recommended baseline: Python 3.10 or 3.11 in a virtual environment. The pinned MediaPipe release below uses the `mp.solutions.hands` API used by this reference script.

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

Before running the script, update `SERIAL_PORT` in `hand_tracking.py` to the Arduino's actual serial device. On macOS, run `ls /dev/cu.*` in Terminal with the Arduino connected. The port commonly begins with `/dev/cu.usbmodem` or `/dev/cu.usbserial`, but the suffix is machine-specific.

## Arduino / LED setup

The reference Arduino sketch uses digital pins D2–D6 for five LEDs and assumes each LED has an appropriate series resistor. Check the LED polarity and your own wiring. The Arduino and Python script must use the same baud rate (9600 by default).

## Run it

1. Upload `arduino_led_receiver.ino` to the Uno.
2. Connect the Uno to the Mac by USB and identify the serial port.
3. Set that port in `hand_tracking.py`.
4. Activate the Python virtual environment and run `python hand_tracking.py`.
5. Hold one hand in the webcam view. The detected count is sent to the Uno and displayed on-screen.
6. Press `q` in the camera window to exit.

## Pipeline

1. OpenCV captures and mirrors a webcam frame.
2. MediaPipe Hands estimates 21 hand landmarks.
3. The script compares fingertip and joint positions to estimate the number of raised fingers.
4. pySerial sends one digit and a newline to the Arduino.
5. The Arduino reads the digit and turns on the first N LEDs.

## Known limitations

- Finger counting is a simple geometric heuristic, not a trained custom model. Hand angle, occlusion, and the thumb's orientation can affect the result.
- The thumb comparison assumes the mirrored selfie-style camera frame. Adjust the handedness condition if your webcam or MediaPipe configuration is different.
- Serial devices are operating-system-specific. Do not copy the example macOS port literally; discover the current device on your own computer.
- This is a reconstructed reference implementation, not the original tutorial's exact script.