#pragma once
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

class BLEManager {
public:
    void init();
    void updateECG(int ecgVal, bool leadsOff);
    void updateMAX(uint32_t ir, uint32_t red);
    void updateMPU(float accX, float accY, float accZ, float gyroX, float gyroY, float gyroZ);
    bool isConnected();
    
private:
    BLEServer* pServer = nullptr;
    BLECharacteristic* pCharacteristicECG = nullptr;
    BLECharacteristic* pCharacteristicMAX = nullptr;
    BLECharacteristic* pCharacteristicMPU = nullptr;
    bool deviceConnected = false;
    unsigned long connectionTime = 0;
    
    class ServerCallbacks: public BLEServerCallbacks {
        BLEManager* manager;
    public:
        ServerCallbacks(BLEManager* m) : manager(m) {}
        void onConnect(BLEServer* pServer);
        void onDisconnect(BLEServer* pServer);
    };
    friend class ServerCallbacks;
};
