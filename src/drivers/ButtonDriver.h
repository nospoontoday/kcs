#pragma once

#include <Arduino.h>
#include "core/Events.h"

class ButtonDriver {
public:
    void begin();
    void poll(unsigned long currentMillis);
    EventType getLastEvent() const;
};
