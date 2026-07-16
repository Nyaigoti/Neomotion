#pragma once
#include <Arduino.h>

class SensorECG {
public:
    void init(uint8_t pinOut, uint8_t pinLoPlus, uint8_t pinLoMinus, uint8_t pinSdn);
    // TODO: Add data reading methods in Phase 2

private:
    uint8_t _pinOut;
    uint8_t _pinLoPlus;
    uint8_t _pinLoMinus;
};
