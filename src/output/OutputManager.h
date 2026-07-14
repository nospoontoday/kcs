#pragma once

#include <Arduino.h>
#include "output/LedController.h"

class OutputManager {
public:
    OutputManager();
    void updateOutputs(unsigned long currentMillis, const Port ports[], int numPorts, int selectedPort);

private:
    LedController ledController;
};
