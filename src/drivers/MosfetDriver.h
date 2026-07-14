#pragma once

#include <Arduino.h>

class MosfetDriver {
public:
    void begin();
    void enable(int portIndex);
    void disable(int portIndex);
};
