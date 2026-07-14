#include "drivers/EspNowDriver.h"

void EspNowDriver::begin() {
}

void EspNowDriver::update(unsigned long) {
}

bool EspNowDriver::send(DeviceId, const uint8_t*, uint8_t) {
    return false;
}

bool EspNowDriver::receive(uint8_t*, uint8_t, uint8_t* actualLength, DeviceId* sourceId) {
    *actualLength = 0;
    *sourceId = UNPAIRED_ID;
    return false;
}
