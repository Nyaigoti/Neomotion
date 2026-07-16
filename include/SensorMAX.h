#pragma once
#include <Wire.h>
#include "MAX30105.h"

class SensorMAX {
public:
    bool init(TwoWire *wire);
    // TODO: Add data reading methods in Phase 2

private:
    MAX30105 particleSensor;
};
