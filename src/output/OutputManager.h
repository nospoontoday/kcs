#pragma once

#include <Arduino.h>
#include "output/LedController.h"

class OutputManager {
public:
    OutputManager();
    void updateOutputs(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation);

private:
    LedController ledController;
};
