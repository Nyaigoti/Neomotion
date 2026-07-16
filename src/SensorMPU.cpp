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
