#include "SensorMAX.h"
#include <Arduino.h>

bool SensorMAX::init(TwoWire *wire) {
    // Note: The SparkFun library MAX30105 class supports the MAX30102
    if (!particleSensor.begin(*wire, I2C_SPEED_FAST)) {
        return false;
    }
    
    // Configure sensor with default settings: 
    // LED_Brightness=60, sampleAverage=4, ledMode=2(Red+IR), sampleRate=100
    particleSensor.setup(60, 4, 2, 100, 411, 4096); 
    return true;
}
