#include "BLEManager.h"
#include "Config.h"

void BLEManager::ServerCallbacks::onConnect(BLEServer* pServer) {
    manager->deviceConnected = true;
    manager->connectionTime = millis();
    Serial.println("BLE Client Connected!");
}

void BLEManager::ServerCallbacks::onDisconnect(BLEServer* pServer) {
    manager->deviceConnected = false;
    Serial.println("BLE Client Disconnected! Restarting advertising...");
    pServer->startAdvertising(); // restart advertising
}

void BLEManager::init() {
    BLEDevice::init("NeoMotion_Belt");
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks(this));

    BLEService *pService = pServer->createService(BLE_SERVICE_UUID);

    // ECG Characteristic
    pCharacteristicECG = pService->createCharacteristic(
                      BLE_CHAR_ECG_UUID,
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
    pCharacteristicECG->addDescriptor(new BLE2902());

    // MAX Characteristic
    pCharacteristicMAX = pService->createCharacteristic(
                      BLE_CHAR_MAX_UUID,
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
    pCharacteristicMAX->addDescriptor(new BLE2902());

    // MPU Characteristic
    pCharacteristicMPU = pService->createCharacteristic(
                      BLE_CHAR_MPU_UUID,
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
    pCharacteristicMPU->addDescriptor(new BLE2902());

    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(BLE_SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections issue
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
    Serial.println("BLE Initialization Complete. Advertising...");
}

void BLEManager::updateECG(int ecgVal, bool leadsOff) {
    if (!deviceConnected) return;
    
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%d,%d", ecgVal, leadsOff ? 1 : 0);
    pCharacteristicECG->setValue((uint8_t*)buffer, strlen(buffer));
    pCharacteristicECG->notify();
}

void BLEManager::updateMAX(uint32_t ir, uint32_t red) {
    if (!deviceConnected) return;
    
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%u,%u", ir, red);
    pCharacteristicMAX->setValue((uint8_t*)buffer, strlen(buffer));
    pCharacteristicMAX->notify();
}

void BLEManager::updateMPU(float accX, float accY, float accZ, float gyroX, float gyroY, float gyroZ) {
    if (!deviceConnected) return;
    
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f", accX, accY, accZ, gyroX, gyroY, gyroZ);
    pCharacteristicMPU->setValue((uint8_t*)buffer, strlen(buffer));
    pCharacteristicMPU->notify();
}

bool BLEManager::isConnected() {
    return deviceConnected && (millis() - connectionTime > 2000);
}
