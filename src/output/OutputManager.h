#pragma once

#include <Arduino.h>
#include "output/LedController.h"

class OutputManager {
public:
    OutputManager();
    void updateOutputs(unsigned long currentMillis);

private:
    LedController ledController;
};
