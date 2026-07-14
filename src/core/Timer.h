#pragma once

#include <Arduino.h>

class Timer {
public:
    Timer();
    void update(unsigned long currentMillis);
    bool shouldTick(unsigned long currentMillis) const;
    bool isSelectionTimedOut(unsigned long currentMillis) const;
    void resetInteractionTime(unsigned long currentMillis);
    void markTicked(unsigned long currentMillis);

private:
    unsigned long lastTimerTick;
    unsigned long lastInteractionTime;
    static constexpr unsigned long tickInterval = 1000;
};
