#include "core/Timer.h"
#include "config/TimingConfig.h"
#include "core/Events.h"

Timer::Timer()
    : lastTimerTick(0), lastInteractionTime(0) {}

void Timer::update(unsigned long currentMillis, bool activityDetected) {
    if (activityDetected) {
        lastInteractionTime = currentMillis;
    }

    if (currentMillis - lastTimerTick >= TICK_INTERVAL_MS) {
        lastTimerTick = currentMillis;
        fireEvent(EventType::TIMER_TICK);
    }

    if (currentMillis - lastInteractionTime >= SELECTION_TIMEOUT_MS) {
        lastInteractionTime = currentMillis;
        fireEvent(EventType::SELECTION_TIMEOUT);
    }
}

// Future refactor: replace processEvent() call with event queue emission.
// The detect-then-act pattern is preserved here to make that swap trivial.
void Timer::fireEvent(EventType event) {
    processEvent(event);
}
