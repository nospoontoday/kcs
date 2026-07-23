#pragma once

#include "input/Button.h"
#include "core/Events.h"

class ButtonManager {
public:
    ButtonManager(int cyclePin);
    void update(unsigned long currentMillis);
    EventType getLastEvent();

private:
    Button btnCycle;
    EventType lastEvent;
};
