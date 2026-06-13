#include "HX711.h"

// Pin definitions
const int LOADCELL_DOUT_PIN = 3;
const int LOADCELL_SCK_PIN = 2;

// Calibration factor (Adjust this value according to your calibration)
float calibration_factor = 32767; 

HX711 scale;

void setup() {
  Serial.begin(9600);
  Serial.println("HX711 Thrust Stand");

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calibration_factor); // Set the calibration factor
  scale.tare(); // Reset the scale to 0

  Serial.println("Thrust Stand Ready");
}

void loop() {
  if (scale.is_ready()) {
    float thrust = scale.get_units(10); // Read average of 10 readings
    Serial.print("Thrust: ");
    Serial.print(thrust);
    Serial.println(" kg");
  } else {
    Serial.println("HX711 not found.");
  }

  delay(100); // Adjust the delay as needed
}
\
// Uncomment the code below for calibration process
/*
void loop() {
  if (scale.is_ready()) {
    long reading = scale.read();
    Serial.print("Reading: ");
    Serial.println(reading);
  } else {
    Serial.println("HX711 not found.");
  }

  delay(100);
}
*/
