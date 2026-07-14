#pragma once

#include <Arduino.h>
#include "protocol/Protocol.h"

class EspNowDriver {
public:
    void begin();
    void update(unsigned long currentMillis);
    bool send(DeviceId destinationId, const uint8_t* data, uint8_t length);
    bool receive(uint8_t* buffer, uint8_t maxLength, uint8_t* actualLength, DeviceId* sourceId);
};
