// Hall Effect sensor-based tipping bucket rain gauge counter
// Each pulse = fixed amount of rain (e.g., 0.2794 mm per tip)

const int hallPin = 2;  // Connected to the tipping bucket with hall sensor
volatile int pulseCount = 0;
const float mmPerTip = 0.2794;  // Adjust based on your bucket design

void setup() {
  Serial.begin(9600);
  pinMode(hallPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(hallPin), countPulse, FALLING);
  Serial.println("Rainfall Measurement Started...");
}

void loop() {
  float totalRain = pulseCount * mmPerTip;

  Serial.print("Total Rainfall: ");
  Serial.print(totalRain, 2);  // Print with 2 decimal places
  Serial.println(" mm");

  delay(1000);  // Update every 1 second
}

void countPulse() {
  pulseCount++;
}
