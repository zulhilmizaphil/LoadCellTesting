// Load Cell Testing Code
// This example demonstrates how to use the HX711 load cell amplifier

#include "HX711.h"

// HX711 circuit wiring
const int LOADCELL_DOUT_PIN = 2;
const int LOADCELL_CLK_PIN = 3;

HX711 scale;

void setup() {
  Serial.begin(9600);
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_CLK_PIN);
  
  // Calibration factor (this needs to be determined for your specific load cell)
  // You'll need to calibrate by placing a known weight on the load cell
  scale.set_scale(2280.f);
  scale.tare();
  
  Serial.println("HX711 Load Cell Initialized");
  Serial.println("Place load cell on a flat surface");
  Serial.println("Waiting for stabilization...");
  delay(2000);
}

void loop() {
  if (scale.is_ready()) {
    long reading = scale.read();
    Serial.print("Raw reading: ");
    Serial.println(reading);
    
    float weight = scale.get_units(10);
    Serial.print("Weight: ");
    Serial.print(weight);
    Serial.println(" kg");
    
    delay(500);
  } else {
    Serial.println("HX711 not found.");
    delay(1000);
  }
}
