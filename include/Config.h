#pragma once
#include <Arduino.h>

// ==========================================
// PIN DEFINITIONS
// ==========================================

// I2C0 Pins for MPU6050 (Fetal Movement)
#define MPU_SDA 21
#define MPU_SCL 22

// I2C1 Pins for MAX30102 (HR / SpO2)
#define MAX_SDA 16
#define MAX_SCL 17

// AD8232 Pin Connections (ECG)
#define PIN_OUTPUT 34   // Analog input for ECG signal
#define PIN_LO_PLUS 25  // Leads Off Positive (Digital Input)
#define PIN_LO_MINUS 26 // Leads Off Negative (Digital Input)
#define PIN_SDN 27      // Shutdown pin (Digital Output)
