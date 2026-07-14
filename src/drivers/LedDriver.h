#pragma once

#include <Arduino.h>
#include "core/ChargingStation.h"

class LedDriver {
public:
    void begin();
    void update(const ChargingStation& station, unsigned long currentMillis);
};
