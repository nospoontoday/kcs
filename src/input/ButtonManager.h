#pragma once

#include "input/Button.h"
#include "core/Events.h"

class ButtonManager {
public:
    ButtonManager(int cyclePin, int timerPin);
    void update(unsigned long currentMillis);
    EventType getLastEvent() const;

private:
    Button btnCycle;
    Button btnTimer;
    EventType lastEvent;
};
