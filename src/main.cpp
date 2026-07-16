#include <Arduino.h>
#include <Wire.h>
#include "Config.h"
#include "SensorMPU.h"
#include "SensorMAX.h"
#include "SensorECG.h"

// ==========================================
// GLOBAL BUS & SENSOR OBJECTS
// ==========================================
TwoWire I2CMPU = TwoWire(0);
TwoWire I2CMAX = TwoWire(1);

SensorMPU mpuSensor;
SensorMAX maxSensor;
SensorECG ecgSensor;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- NeoMotion Modular Initialization Start ---");

  // 1. Initialize ECG Hardware
  Serial.println("Initializing AD8232...");
  ecgSensor.init(PIN_OUTPUT, PIN_LO_PLUS, PIN_LO_MINUS, PIN_SDN);

  // 2. Initialize I2C Buses
  I2CMPU.begin(MPU_SDA, MPU_SCL, 100000); // 100kHz for MPU6050
  I2CMAX.begin(MAX_SDA, MAX_SCL, 400000); // 400kHz for MAX30102

  // 3. Initialize MPU6050
  Serial.print("Initializing MPU6050... ");
  if (mpuSensor.init(&I2CMPU)) {
      Serial.println("SUCCESS!");
  } else {
      Serial.println("FAILED! Check wiring.");
  }

  // 4. Initialize MAX30102
  Serial.print("Initializing MAX30102... ");
  if (maxSensor.init(&I2CMAX)) {
      Serial.println("SUCCESS!");
  } else {
      Serial.println("FAILED! Check wiring.");
  }

  Serial.println("--- Phase 1: Hardware Initialization Complete ---");
}

void loop() {
  // Empty for now - data acquisition comes in Phase 2
  delay(100);
}