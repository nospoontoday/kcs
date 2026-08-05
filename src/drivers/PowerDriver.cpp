#include "drivers/PowerDriver.h"
#include "hal/Hal.h"

void PowerDriver::begin(int pin) {
    Hal::pinMode(pin, Hal::Output);
}

void PowerDriver::enable(int pin) {
    Hal::digitalWrite(pin, Hal::Low);  // active-low relay: LOW = relay ON
}

void PowerDriver::disable(int pin) {
    Hal::digitalWrite(pin, Hal::High);  // active-low relay: HIGH = relay OFF
}
