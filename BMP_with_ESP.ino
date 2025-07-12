#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>

#define BMP280_I2C_ADDR 0x76
Adafruit_BMP280 bmp;

void setup() {
  Serial.begin(9600);        // → this goes out to the ESP32
  while (!Serial);

  if (!bmp.begin(BMP280_I2C_ADDR)) {
    // Sensor not found
    while (1) {
      Serial.println("BMP280 not found!");
      delay(1000);
    }
  }
}

void loop() {
  float T = bmp.readTemperature();    // °C
  float P = bmp.readPressure() / 100.0F; // hPa

  // send two lines, each prefixed
  Serial.print("Temp: ");
  Serial.println(T, 2);               // e.g. "Temp: 25.32"
  Serial.print("Pressure: ");
  Serial.println(P, 2);               // e.g. "Pressure: 1002.45"

  delay(2000);
}
