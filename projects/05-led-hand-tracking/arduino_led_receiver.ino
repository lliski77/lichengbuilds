/*
  LED Hand Tracking — Arduino serial receiver reference implementation
  Reconstructed for this portfolio; not the original filmed-build sketch.

  Arduino Uno receives a digit 0..5 over USB serial and lights the first N LEDs.
  Example wiring: LEDs on D2..D6, each with an appropriate series resistor.
  Match BAUD_RATE to the Python script.
*/
constexpr unsigned long BAUD_RATE = 9600;
const uint8_t LED_PINS[] = {2, 3, 4, 5, 6};
constexpr uint8_t LED_COUNT = sizeof(LED_PINS) / sizeof(LED_PINS[0]);

void showFingerCount(uint8_t count) {
  for (uint8_t i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], (i < count) ? HIGH : LOW);
  }
}

void setup() {
  Serial.begin(BAUD_RATE);
  Serial.setTimeout(60);
  for (uint8_t pin : LED_PINS) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

void loop() {
  if (Serial.available() > 0) {
    int received = Serial.parseInt();
    if (received >= 0 && received <= LED_COUNT) {
      showFingerCount(static_cast<uint8_t>(received));
    }
    // Discard the remainder of this line so the next parse begins cleanly.
    while (Serial.available() > 0) {
      char ch = static_cast<char>(Serial.read());
      if (ch == '\n') break;
    }
  }
}