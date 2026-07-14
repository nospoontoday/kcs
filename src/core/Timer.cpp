#include "core/Timer.h"
#include "config/Config.h"

Timer::Timer()
    : lastTimerTick(0), lastInteractionTime(0) {}

void Timer::update(unsigned long currentMillis) {
    if (currentMillis - lastTimerTick >= tickInterval) {
        lastTimerTick = currentMillis;
    }
}

bool Timer::shouldTick(unsigned long currentMillis) const {
    return (currentMillis - lastTimerTick) >= tickInterval;
}

bool Timer::isSelectionTimedOut(unsigned long currentMillis) const {
    return (currentMillis - lastInteractionTime) >= SELECTION_TIMEOUT;
}

void Timer::resetInteractionTime(unsigned long currentMillis) {
    lastInteractionTime = currentMillis;
}

void Timer::markTicked(unsigned long currentMillis) {
    lastTimerTick = currentMillis;
}
