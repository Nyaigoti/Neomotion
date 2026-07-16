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

// ==========================================
// BLE CONFIGURATION
// ==========================================
#define BLE_SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define BLE_CHAR_ECG_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define BLE_CHAR_MAX_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a9"
#define BLE_CHAR_MPU_UUID "beb5483e-36e1-4688-b7f5-ea07361b26aa"
