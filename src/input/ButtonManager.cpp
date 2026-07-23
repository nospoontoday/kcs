#include "input/ButtonManager.h"

ButtonManager::ButtonManager(int cyclePin)
    : btnCycle(cyclePin), lastEvent(EventType::NONE) {}

void ButtonManager::update(unsigned long currentMillis) {
    if (btnCycle.isPressed(currentMillis)) {
        lastEvent = EventType::BUTTON_CYCLE_PRESSED;
        processEvent(lastEvent);
    }
}

EventType ButtonManager::getLastEvent() {
    EventType e = lastEvent;
    lastEvent = EventType::NONE;
    return e;
}
