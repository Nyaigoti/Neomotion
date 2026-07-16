#pragma once
#include <Wire.h>
#include "MAX30105.h"

class SensorMAX {
public:
    bool init(TwoWire *wire);
    bool readData(uint32_t &ir, uint32_t &red);

private:
    MAX30105 particleSensor;
};
