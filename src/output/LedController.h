#pragma once

#include <Arduino.h>
#include "core/ChargingStation.h"

class LedController {
public:
    void update(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation);
};
