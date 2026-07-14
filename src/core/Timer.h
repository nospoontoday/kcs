#pragma once

#include <Arduino.h>
#include "core/Events.h"

class Timer {
public:
    Timer();
    void update(unsigned long currentMillis, bool activityDetected);

private:
    void fireEvent(EventType event);

    unsigned long lastTimerTick;
    unsigned long lastInteractionTime;
    static constexpr unsigned long tickInterval = 1000;
};
