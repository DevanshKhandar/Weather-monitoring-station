const int sensorPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const char* directions[8] = {
  "North", "NE", "East", "SE", "South", "SW", "West", "NW"
};

unsigned long lastPrintTime[8] = {0};
const unsigned long printInterval = 1000;  // 1 sec interval for continuous prints

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 8; i++) {
    pinMode(sensorPins[i], INPUT_PULLUP);
  }
}

void loop() {
  unsigned long currentTime = millis();

  for (int i = 0; i < 8; i++) {
    bool reading = digitalRead(sensorPins[i]);

    // Add a small check to confirm it stays HIGH for a short duration (noise rejection)
    if (reading == HIGH) {
      delay(5);  // small debounce
      if (digitalRead(sensorPins[i]) == HIGH) {
        // Confirmed beam blocked
        if (currentTime - lastPrintTime[i] >= printInterval) {
          Serial.print("Direction: ");
          Serial.println(directions[i]);
          lastPrintTime[i] = currentTime;
        }
      }
    } else {
      // Reset timer when beam is unblocked
      lastPrintTime[i] = 0;
    }
  }
}
