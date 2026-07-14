#pragma once

#include <Arduino.h>
#include "core/Port.h"

class DisplayDriver {
public:
    void begin();
    void update(const Port& port, int portIndex);
};
