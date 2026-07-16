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

bool SensorECG::readData(int &ecgValue, bool &leadsOff) {
    leadsOff = (digitalRead(_pinLoPlus) == 1 || digitalRead(_pinLoMinus) == 1);
    if (!leadsOff) {
        ecgValue = analogRead(_pinOut);
        return true;
    }
    ecgValue = 0;
    return false;
}
