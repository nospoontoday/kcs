#include "drivers/PowerDriver.h"
#include "hal/Gpio.h"

void PowerDriver::begin(int pin) {
    Gpio::pinMode(pin, Gpio::Output);
}

void PowerDriver::enable(int pin) {
    Gpio::digitalWrite(pin, Gpio::High);
}

void PowerDriver::disable(int pin) {
    Gpio::digitalWrite(pin, Gpio::Low);
}
