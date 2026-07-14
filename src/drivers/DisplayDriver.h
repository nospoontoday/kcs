#pragma once

#include <Arduino.h>
#include "core/ChargingStation.h"

class DisplayDriver {
public:
    void begin();
    void update(const ChargingStation& station, int stationIndex);
};
