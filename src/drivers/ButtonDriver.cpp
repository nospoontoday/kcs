#include "drivers/ButtonDriver.h"

void ButtonDriver::begin() {
}

void ButtonDriver::poll(unsigned long) {
}

EventType ButtonDriver::getLastEvent() const {
    return EventType::NONE;
}
