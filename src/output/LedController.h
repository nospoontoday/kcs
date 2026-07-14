#pragma once

#include <Arduino.h>
#include "core/Port.h"

class LedController {
public:
    void update(unsigned long currentMillis, const Port ports[], int numPorts, int selectedPort);
};
