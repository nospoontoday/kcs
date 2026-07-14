#include "drivers/LedDriver.h"
#include "hal/Hal.h"

void LedDriver::begin(int pin) {
    Hal::pinMode(pin, Hal::Output);
}

void LedDriver::write(int pin, bool on) {
    Hal::digitalWrite(pin, on ? Hal::High : Hal::Low);
}
