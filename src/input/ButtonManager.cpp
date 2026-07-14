#include "input/ButtonManager.h"

ButtonManager::ButtonManager(int cyclePin, int timerPin)
    : btnCycle(cyclePin), btnTimer(timerPin), lastEvent(EventType::NONE) {}

void ButtonManager::update(unsigned long currentMillis) {
    lastEvent = EventType::NONE;

    if (btnCycle.isPressed(currentMillis)) {
        lastEvent = EventType::BUTTON_CYCLE_PRESSED;
        processEvent(lastEvent);
    }

    if (btnTimer.isPressed(currentMillis)) {
        lastEvent = EventType::BUTTON_TIMER_PRESSED;
        processEvent(lastEvent);
    }
}

EventType ButtonManager::getLastEvent() const {
    return lastEvent;
}
