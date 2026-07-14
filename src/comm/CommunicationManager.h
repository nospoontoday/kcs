#pragma once

#include <Arduino.h>
#include "config/Config.h"
#include "protocol/Protocol.h"
#include "drivers/EspNowDriver.h"

class CommunicationManager {
public:
    void begin();
    void update(unsigned long currentMillis);

    bool sendStationStatus(int stationIndex);

private:
    EspNowDriver espNow;
    uint8_t stationSequence[NUM_STATIONS];
};
