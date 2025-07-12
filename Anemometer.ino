// === PIN & SENSOR CONFIG ===
const int   ANEM_PIN             = A0;      // Analog pin
const float R_BURDEN             = 250.0;   // Ω (burden resistor)
const float MIN_CURR             = 4.0;     // mA at zero wind
const float MAX_CURR             = 20.0;    // mA at full‑scale wind
const float MAX_WIND_SPEED_MS    = 30.0;    // m/s at MAX_CURR

// === CALIBRATION & FILTERING ===
const float CALIBRATION_FACTOR   = 2.0;     // multiply raw result by 2.0 if it reads half
const int   MA_WINDOW            = 10;      // moving‑average window size
const float EMA_ALPHA            = 0.2;     // 0.0–1.0, lower = smoother/slower

float maBuffer[MA_WINDOW];
int   maIndex = 0;
float emaValue = 0;

void setup() {
  Serial.begin(9600);
  // initialize MA buffer and EMA
  for(int i = 0; i < MA_WINDOW; i++) maBuffer[i] = 0;
  emaValue = 0;
}

void loop() {
  // 1) Read raw analog and convert to m/s
  int   rawADC = analogRead(ANEM_PIN);               // 0–1023
  float voltage = (rawADC / 1023.0) * 5.0;           // V across R_burden
  float current_mA = (voltage / R_BURDEN) * 1000.0;  // mA
  current_mA = constrain(current_mA, MIN_CURR, MAX_CURR);

  float windSpeed_ms = ((current_mA - MIN_CURR) / (MAX_CURR - MIN_CURR))
                        * MAX_WIND_SPEED_MS;

  // 2) Apply calibration factor
  windSpeed_ms *= CALIBRATION_FACTOR;

  // 3a) Moving‑average filter
  maBuffer[maIndex++] = windSpeed_ms;
  if(maIndex >= MA_WINDOW) maIndex = 0;
  float maSum = 0;
  for(int i = 0; i < MA_WINDOW; i++) maSum += maBuffer[i];
  float wind_ma = maSum / MA_WINDOW;

  // 3b) Exponential moving average (alternative)
  emaValue = (EMA_ALPHA * windSpeed_ms) + ((1 - EMA_ALPHA) * emaValue);

  // 4) Convert to km/h
  float wind_kmh_raw = windSpeed_ms * 3.6;
  float wind_kmh_ma  = wind_ma      * 3.6;
  float wind_kmh_ema = emaValue     * 3.6;

  // 5) Print all three for comparison
  Serial.print("Raw: ");
  Serial.print(wind_kmh_raw, 1);
  Serial.print(" km/h  |  MA: ");
  Serial.print(wind_kmh_ma, 1);
  Serial.print(" km/h  |  EMA: ");
  Serial.print(wind_kmh_ema, 1);
  Serial.println(" km/h");

  delay(500);
}
