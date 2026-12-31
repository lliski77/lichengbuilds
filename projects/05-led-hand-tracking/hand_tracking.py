"""LED Hand Tracking — documented reference implementation.

Reconstructed from the project description and portfolio footage; not the
original tutorial script. It counts raised fingers with MediaPipe Hands and
sends the count (0–5) to an Arduino over USB serial.

Install: python -m pip install -r requirements.txt
Run:     python hand_tracking.py
"""
from __future__ import annotations

import os
import sys
import time
from typing import Optional

import cv2
import mediapipe as mp
import serial

# Set ARDUINO_PORT in your shell or edit the default for your Mac.
# Example discovery command on macOS: ls /dev/cu.*
SERIAL_PORT = os.environ.get("ARDUINO_PORT", "/dev/cu.usbmodemXXXX")
BAUD_RATE = 9600
CAMERA_INDEX = 0

mp_hands = mp.solutions.hands
mp_draw = mp.solutions.drawing_utils


def count_fingers(hand_landmarks, handedness: str) -> int:
    """Estimate raised fingers using fingertip vs. joint positions.

    The image is mirrored before MediaPipe processes it, so the thumb's
    horizontal comparison is selected using MediaPipe's handedness label.
    This is a straightforward heuristic and works best with a mostly upright,
    unobstructed hand.
    """
    points = hand_landmarks.landmark
    count = 0

    thumb_tip = points[4]
    thumb_ip = points[3]
    if handedness == "Right":
        thumb_is_up = thumb_tip.x < thumb_ip.x
    else:
        thumb_is_up = thumb_tip.x > thumb_ip.x
    if thumb_is_up:
        count += 1

    # Index, middle, ring, pinky: fingertip must be above its PIP joint.
    for tip_id, pip_id in ((8, 6), (12, 10), (16, 14), (20, 18)):
        if points[tip_id].y < points[pip_id].y:
            count += 1
    return max(0, min(5, count))


def open_serial() -> serial.Serial:
    try:
        device = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1, write_timeout=0.5)
    except serial.SerialException as exc:
        raise RuntimeError(
            f"Could not open Arduino serial port {SERIAL_PORT!r}. "
            "Set ARDUINO_PORT to the current device (see README)."
        ) from exc
    time.sleep(2.0)  # Many Uno boards reset when the serial connection opens.
    device.reset_input_buffer()
    return device


def main() -> int:
    try:
        arduino = open_serial()
    except RuntimeError as exc:
        print(exc, file=sys.stderr)
        return 1

    camera = cv2.VideoCapture(CAMERA_INDEX)
    if not camera.isOpened():
        print("Could not open webcam. Check CAMERA_INDEX and camera permissions.", file=sys.stderr)
        arduino.close()
        return 1

    last_sent: Optional[int] = None
    try:
        with mp_hands.Hands(
            static_image_mode=False,
            max_num_hands=1,
            min_detection_confidence=0.7,
            min_tracking_confidence=0.7,
        ) as hands:
            while True:
                ok, frame = camera.read()
                if not ok:
                    print("Webcam frame was unavailable; stopping.", file=sys.stderr)
                    break

                frame = cv2.flip(frame, 1)
                rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
                results = hands.process(rgb)
                finger_count = 0

                if results.multi_hand_landmarks:
                    for hand_landmarks, handedness_info in zip(
                        results.multi_hand_landmarks, results.multi_handedness
                    ):
                        label = handedness_info.classification[0].label
                        finger_count = count_fingers(hand_landmarks, label)
                        mp_draw.draw_landmarks(
                            frame, hand_landmarks, mp_hands.HAND_CONNECTIONS
                        )
                        break

                # Send only when the count changes to avoid flooding the serial link.
                if finger_count != last_sent and arduino.is_open:
                    arduino.write(f"{finger_count}\n".encode("ascii"))
                    last_sent = finger_count

                cv2.putText(
                    frame,
                    f"Fingers: {finger_count}",
                    (18, 42),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    1.0,
                    (70, 255, 90),
                    2,
                    cv2.LINE_AA,
                )
                cv2.imshow("Hand Tracking", frame)
                if cv2.waitKey(1) & 0xFF == ord("q"):
                    break
    except serial.SerialException as exc:
        print(f"Serial communication failed: {exc}", file=sys.stderr)
        return 1
    finally:
        camera.release()
        cv2.destroyAllWindows()
        if arduino.is_open:
            arduino.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())