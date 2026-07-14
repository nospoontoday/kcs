#include "hal/Hal.h"
#include <Arduino.h>

void Hal::pinMode(int pin, Mode mode) {
    ::pinMode(pin, static_cast<int>(mode));
}

void Hal::digitalWrite(int pin, Level value) {
    ::digitalWrite(pin, static_cast<int>(value));
}

int Hal::digitalRead(int pin) {
    return ::digitalRead(pin);
}

unsigned long Hal::millis() {
    return ::millis();
}

void Hal::delay(unsigned long ms) {
    ::delay(ms);
}
