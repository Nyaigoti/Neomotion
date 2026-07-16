#pragma once
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

class SensorMPU {
public:
    bool init(TwoWire *wire);
    bool readData(float &accX, float &accY, float &accZ, float &gyroX, float &gyroY, float &gyroZ);

private:
    Adafruit_MPU6050 mpu;
};
