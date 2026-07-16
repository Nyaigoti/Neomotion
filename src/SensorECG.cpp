#include "SensorECG.h"

void SensorECG::init(uint8_t pinOut, uint8_t pinLoPlus, uint8_t pinLoMinus, uint8_t pinSdn) {
    _pinOut = pinOut;
    _pinLoPlus = pinLoPlus;
    _pinLoMinus = pinLoMinus;

    pinMode(_pinLoPlus, INPUT);
    pinMode(_pinLoMinus, INPUT);
    
    pinMode(pinSdn, OUTPUT);
    digitalWrite(pinSdn, HIGH); // Take the AD8232 out of shutdown mode
}
