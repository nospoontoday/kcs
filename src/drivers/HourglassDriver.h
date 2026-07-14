#pragma once

#include <Arduino.h>

class HourglassDriver {
public:
    void begin();
    void update(unsigned long currentMillis);
};
