/*
  Reference Arduino sketch for the hand-tracking project.
  Receives 0-5 over serial and lights that many LEDs on D2-D6.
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
    // Clear the rest of this line.
    while (Serial.available() > 0) {
      char ch = static_cast<char>(Serial.read());
      if (ch == '\n') break;
    }
  }
}