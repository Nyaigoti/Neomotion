#include <Arduino.h>
#include <unity.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void test_mpu6050_connection(void) {
    // Attempt to initialize the MPU6050 on default 0x68, then try 0x69
    bool success = mpu.begin(0x68) || mpu.begin(0x69);
    TEST_ASSERT_TRUE_MESSAGE(success, "Failed to find MPU6050 chip on I2C bus (tried 0x68 and 0x69)");
}

void test_mpu6050_readings(void) {
    sensors_event_t a = {0}, g = {0}, temp = {0};
    // Get new sensor events with the readings
    mpu.getEvent(&a, &g, &temp);
    
    // Check if the temperature is somewhat reasonable (temp should be > 0 for standard room temps)
    TEST_ASSERT_GREATER_THAN(0.0, temp.temperature);

    // Check Linear Acceleration (Total magnitude should be near Earth's gravity, approx 9.8 m/s^2)
    // We check the squared magnitude to avoid needing math.h for sqrt. (8^2 = 64, 12^2 = 144)
    float accel_sq = (a.acceleration.x * a.acceleration.x) + 
                     (a.acceleration.y * a.acceleration.y) + 
                     (a.acceleration.z * a.acceleration.z);
    TEST_ASSERT_GREATER_THAN(64.0, accel_sq);
    TEST_ASSERT_LESS_THAN(144.0, accel_sq);

    // Check Angular Velocity (Should be near 0 if stationary, but definitely within reasonable limits)
    TEST_ASSERT_GREATER_THAN(-10.0, g.gyro.x);
    TEST_ASSERT_LESS_THAN(10.0, g.gyro.x);
    TEST_ASSERT_GREATER_THAN(-10.0, g.gyro.y);
    TEST_ASSERT_LESS_THAN(10.0, g.gyro.y);
    TEST_ASSERT_GREATER_THAN(-10.0, g.gyro.z);
    TEST_ASSERT_LESS_THAN(10.0, g.gyro.z);
}

void setup() {
    // Wait for >2 secs if board doesn't support software reset via Serial.DTR/RTS
    delay(2000);
    
    // Initialize I2C with SDA = 21, SCL = 22
    Wire.begin(21, 22);
    
    UNITY_BEGIN();
    RUN_TEST(test_mpu6050_connection);
    RUN_TEST(test_mpu6050_readings);
    UNITY_END();
}

void loop() {
    // Test completed, do nothing
    delay(1000);
}
