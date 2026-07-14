#include "hal/Gpio.h"
#include <Arduino.h>

void Gpio::pinMode(int pin, Mode mode) {
    ::pinMode(pin, static_cast<int>(mode));
}

void Gpio::digitalWrite(int pin, Level value) {
    ::digitalWrite(pin, static_cast<int>(value));
}

int Gpio::digitalRead(int pin) {
    return ::digitalRead(pin);
}
