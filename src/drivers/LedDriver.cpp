#include "drivers/LedDriver.h"
#include "hal/Gpio.h"

void LedDriver::begin(int pin) {
    Gpio::pinMode(pin, Gpio::Output);
}

void LedDriver::write(int pin, bool on) {
    Gpio::digitalWrite(pin, on ? Gpio::High : Gpio::Low);
}
