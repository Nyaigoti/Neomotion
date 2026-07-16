#include <Arduino.h>
#include <Wire.h>
#include "Config.h"
#include "SensorMPU.h"
#include "SensorMAX.h"
#include "SensorECG.h"
#include "BLEManager.h"

// ==========================================
// GLOBAL BUS & SENSOR OBJECTS
// ==========================================
TwoWire I2CMPU = TwoWire(0);
TwoWire I2CMAX = TwoWire(1);

SensorMPU mpuSensor;
SensorMAX maxSensor;
SensorECG ecgSensor;
BLEManager bleManager;

// ==========================================
// FREERTOS STRUCTURES & HANDLES
// ==========================================
struct ECGData {
  int val;
  bool leadsOff;
};

struct MAXData {
  uint32_t ir;
  uint32_t red;
};

struct MPUData {
  float accX, accY, accZ;
  float gyroX, gyroY, gyroZ;
};

QueueHandle_t ecgQueue;
QueueHandle_t maxQueue;
QueueHandle_t mpuQueue;

TaskHandle_t TaskECGHandle;
TaskHandle_t TaskI2CHandle;
TaskHandle_t TaskBLEHandle;

// ==========================================
// FREERTOS TASKS
// ==========================================

// Task 1: High-frequency ECG Sampling (Core 1)
void TaskECG(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(10); // 100 Hz (Optimal for BLE without batching)

  for (;;) {
    ECGData data;
    ecgSensor.readData(data.val, data.leadsOff);
    xQueueSend(ecgQueue, &data, 0);
    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// Task 2: Moderate-frequency I2C Sensors (Core 0)
void TaskI2C(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(20); // 50 Hz

  for (;;) {
    MPUData mpu;
    if (mpuSensor.readData(mpu.accX, mpu.accY, mpu.accZ, mpu.gyroX, mpu.gyroY, mpu.gyroZ)) {
      xQueueSend(mpuQueue, &mpu, 0);
    }
    
    // MAX30102 read is blocking if data isn't ready. 
    // Checking data availability first is best, but reading works.
    MAXData max;
    if (maxSensor.readData(max.ir, max.red)) {
      xQueueSend(maxQueue, &max, 0);
    }

    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// Task 3: BLE Transmission and Serial Debugging (Core 1)
void TaskBLE(void *pvParameters) {
  for (;;) {
    bool printed = false;
    
    // Process ALL available items in queues to prevent overflow
    ECGData ecg;
    while (xQueueReceive(ecgQueue, &ecg, 0) == pdPASS) {
      if (bleManager.isConnected()) bleManager.updateECG(ecg.val, ecg.leadsOff);
    }
    
    MAXData max;
    while (xQueueReceive(maxQueue, &max, 0) == pdPASS) {
      if (bleManager.isConnected()) bleManager.updateMAX(max.ir, max.red);
      printed = true;
    }
    
    MPUData mpu;
    while (xQueueReceive(mpuQueue, &mpu, 0) == pdPASS) {
      if (bleManager.isConnected()) bleManager.updateMPU(mpu.accX, mpu.accY, mpu.accZ, mpu.gyroX, mpu.gyroY, mpu.gyroZ);
      if (!bleManager.isConnected()) {
          Serial.printf("MPU: Acc[%.2f, %.2f, %.2f] Gyro[%.2f, %.2f, %.2f]\n", mpu.accX, mpu.accY, mpu.accZ, mpu.gyroX, mpu.gyroY, mpu.gyroZ);
      }
      printed = true;
    }

    if (!bleManager.isConnected() && printed) {
        Serial.println("----------------------------------------");
    }

    vTaskDelay(pdMS_TO_TICKS(10)); // Sleep for 10ms
  }
}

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

  // 5. Initialize BLE
  Serial.print("Initializing BLE... ");
  bleManager.init();
  Serial.println("SUCCESS!");

  Serial.println("--- Phase 1 & 2: Hardware & Sensor Initialization Complete ---");
  Serial.println("--- Phase 3 & 4: Starting FreeRTOS Tasks for BLE & Sensors ---");

  // Initialize Queues
  ecgQueue = xQueueCreate(50, sizeof(ECGData));
  maxQueue = xQueueCreate(10, sizeof(MAXData));
  mpuQueue = xQueueCreate(10, sizeof(MPUData));

  // Initialize FreeRTOS Tasks
  xTaskCreatePinnedToCore(TaskECG, "TaskECG", 4096, NULL, 3, &TaskECGHandle, 1); // Core 1 (High Priority)
  xTaskCreatePinnedToCore(TaskI2C,  "TaskI2C", 4096, NULL, 2, &TaskI2CHandle, 0); // Core 0 (Medium Priority)
  xTaskCreatePinnedToCore(TaskBLE,  "TaskBLE", 4096, NULL, 1, &TaskBLEHandle, 1); // Core 1 (Low Priority)

  // Setup is done, delete the default Arduino loop task
  vTaskDelete(NULL);
}

void loop() {
  // Empty because FreeRTOS tasks handle everything now.
  // This will never be reached since we delete the task in setup().
}