#include "input/Button.h"
#include "hal/Hal.h"
#include "config/TimingConfig.h"

Button::Button(int p)
    : pin(p), lastState(HIGH), currentState(HIGH), lastDebounceTime(0) {}

bool Button::isPressed(unsigned long currentMillis) {
    bool pressed = false;
    int reading = Hal::digitalRead(pin);

    if (reading != lastState) {
        lastDebounceTime = currentMillis;
    }

    if ((currentMillis - lastDebounceTime) > BUTTON_DEBOUNCE_MS) {
        if (reading != currentState) {
            currentState = reading;
            if (currentState == LOW) {
                pressed = true;
            }
        }
    }

    lastState = reading;
    return pressed;
}
