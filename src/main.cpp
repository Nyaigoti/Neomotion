#include <Arduino.h>

// AD8232 Pin Connections
const int PIN_OUTPUT = 34;   // Analog input for ECG signal
const int PIN_LO_PLUS = 25;  // Leads Off Positive (Digital Input)
const int PIN_LO_MINUS = 26; // Leads Off Negative (Digital Input)
const int PIN_SDN = 27;      // Shutdown pin (Digital Output)

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Initializing AD8232 ECG Sensor...");

  // Setup pins
  pinMode(PIN_LO_PLUS, INPUT);  // Setup for leads off detection LO +
  pinMode(PIN_LO_MINUS, INPUT); // Setup for leads off detection LO -
  
  pinMode(PIN_SDN, OUTPUT);
  digitalWrite(PIN_SDN, HIGH);  // Enable the AD8232 (take out of shutdown mode)

  Serial.println("AD8232 Initialization Complete. Waiting for electrodes...");
}

void loop() {
  // Check if the electrodes (leads) are disconnected from the body
  bool leadsOffPlus = digitalRead(PIN_LO_PLUS);
  bool leadsOffMinus = digitalRead(PIN_LO_MINUS);

  if (leadsOffPlus || leadsOffMinus) {
    // If either lead is disconnected, print a warning
    Serial.println("--- Leads off! Please attach electrodes to your body ---");
  } else {
    // Read the analog ECG signal (0-4095 on ESP32)
    int ecgValue = analogRead(PIN_OUTPUT);
    
    // Print the raw value to the serial monitor. 
    // This format works perfectly with the VSCode/Arduino Serial Plotter!
    Serial.print("ECG:");
    Serial.println(ecgValue);
  }
  
  // Delay 10ms gives us ~100 samples per second, which is great for ECG signals
  delay(10);
}