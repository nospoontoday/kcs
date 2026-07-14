#pragma once

#include <Arduino.h>

class Button {
public:
    explicit Button(int pin);
    bool isPressed(unsigned long currentMillis);

private:
    const int pin;
    bool lastState;
    bool currentState;
    unsigned long lastDebounceTime;
    static constexpr unsigned long debounceDelay = 50;
};
