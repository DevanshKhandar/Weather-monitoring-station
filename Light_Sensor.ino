#include <Wire.h>
#include <BH1750.h>

// Create sensor instance
BH1750 lightMeter;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}  // wait for Serial to be ready

  Wire.begin();       // join I2C bus (SDA, SCL)
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println(F("BH1750 initialized successfully"));
  } else {
    Serial.println(F("Error initializing BH1750"));
    while (1);
  }
}

void loop() {
  // read light level (lux)
  float lux = lightMeter.readLightLevel();
  Serial.print(F("Light: "));
  Serial.print(lux);
  Serial.println(F(" lx"));

  delay(1000);
}
