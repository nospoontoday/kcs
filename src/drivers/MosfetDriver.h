#pragma once

#include <Arduino.h>

class MosfetDriver {
public:
    void begin();
    void enable(int stationIndex);
    void disable(int stationIndex);
};
