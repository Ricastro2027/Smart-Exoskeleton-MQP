#include <Arduino.h>

const int potPin = 19; // Pin 19 is Analog Pin A5 on Teensy 4.1

// Calibration constants: adjust these to match your joint's physical limits
const int RAW_MIN = 0;         // Raw ADC value at MIN_ANGLE (e.g., 0° neutral)
const int RAW_MAX = 4095;      // Raw ADC value at MAX_ANGLE
const float MIN_ANGLE = 0.0;   // Minimum joint angle in degrees
const float MAX_ANGLE = 270.0; // Total electrical travel of your pot (often 270° or 300°)

class Potentiometer {
    public:
        float voltage;
        float angle;
        
void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 2000);
  analogReadResolution(12);
}

void loop() {
  rawValue = analogRead(potPin);
  Potentiometer.voltage = rawValue * (3.3 / 4095.0);

  // Linearly map raw ADC reading to joint angle (using float math for precision)
  Potentiometer.angle = MIN_ANGLE + ((float)(rawValue - RAW_MIN) / (RAW_MAX - RAW_MIN)) * (MAX_ANGLE - MIN_ANGLE);

  Serial.print("pot_raw=");
  Serial.print(rawValue);
  Serial.print("\tvoltage=");
  Serial.print(Potentiometer.voltage, 3);
  Serial.print("V\tangle=");
  Serial.print(Potentiometer.angle, 1);
  Serial.println(" deg");

  delay(100);
}
}