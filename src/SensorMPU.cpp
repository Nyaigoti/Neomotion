#include "SensorMPU.h"
#include <Arduino.h>

bool SensorMPU::init(TwoWire *wire) {
    if (!mpu.begin(0x68, wire)) {
        return false;
    }
    
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    
    return true;
}

bool SensorMPU::readData(float &accX, float &accY, float &accZ, float &gyroX, float &gyroY, float &gyroZ) {
    sensors_event_t a, g, temp;
    if (mpu.getEvent(&a, &g, &temp)) {
        accX = a.acceleration.x;
        accY = a.acceleration.y;
        accZ = a.acceleration.z;
        gyroX = g.gyro.x;
        gyroY = g.gyro.y;
        gyroZ = g.gyro.z;
        return true;
    }
    return false;
}
