#pragma once
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

class SensorMPU {
public:
    bool init(TwoWire *wire);
    // TODO: Add data reading methods in Phase 2

private:
    Adafruit_MPU6050 mpu;
};
