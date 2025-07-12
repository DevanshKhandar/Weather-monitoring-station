#include <Wire.h>
#include "Adafruit_LTR390.h"

// Create sensor instance
Adafruit_LTR390 ltr = Adafruit_LTR390();

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  // Initialize I2C on ESP32 SDA=21, SCL=22
  Wire.begin(21, 22);

  // Try to initialize the LTR390
  if (!ltr.begin()) {
    Serial.println("ERROR: LTR390 not found. Check wiring!");
    while (1) delay(10);
  }
  Serial.println("LTR390 detected!");
  
  // Set a reasonable gain and resolution for both sensors
  ltr.setGain(LTR390_GAIN_3);            // 3× gain
  ltr.setResolution(LTR390_RESOLUTION_18BIT);  // 18‑bit resolution
}

void loop() {
  // --- UV measurement ---
  ltr.setMode(LTR390_MODE_UVS);          // switch to UV‑sensor mode :contentReference[oaicite:0]{index=0}
  while (!ltr.newDataAvailable()) {}     // wait for the data-ready flag :contentReference[oaicite:1]{index=1}
  uint32_t uvCounts = ltr.readUVS();     // read raw UV counts :contentReference[oaicite:2]{index=2}

  // --- Ambient (visible) measurement ---
  ltr.setMode(LTR390_MODE_ALS);          // switch to ambient‑light sensor mode :contentReference[oaicite:3]{index=3}
  while (!ltr.newDataAvailable()) {}     // wait for the data-ready flag :contentReference[oaicite:4]{index=4}
  uint32_t alsCounts = ltr.readALS();    // read raw ambient‑light counts :contentReference[oaicite:5]{index=5}

  // Print both
  Serial.print("UV Counts: ");
  Serial.print(uvCounts);
  Serial.print("    ALS Counts: ");
  Serial.println(alsCounts);

  delay(1000);
}
