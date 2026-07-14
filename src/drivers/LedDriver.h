#pragma once

#include <Arduino.h>
#include "core/Port.h"

class LedDriver {
public:
    void begin();
    void update(const Port& port, unsigned long currentMillis);
};
