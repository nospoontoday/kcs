#include "core/Application.h"
#include "config/Config.h"
#include "config/Pins.h"
#include "core/ChargingStationManager.h"
#include "core/FaultManager.h"
#include "core/HourglassManager.h"
#include <Arduino.h>

Application::Application()
    : buttonManager(BUTTON_CYCLE_PIN, BUTTON_TIMER_PIN) {}

void Application::begin() {
    Serial.begin(9600);
    Serial.println("System Started. All LEDs OFF.");

    pinMode(BUTTON_CYCLE_PIN, INPUT_PULLUP);
    pinMode(BUTTON_TIMER_PIN, INPUT_PULLUP);

    initializeStations();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        pinMode(getStationLedPin(i), OUTPUT);
    }
}

void Application::update() {
    unsigned long now = millis();

    buttonManager.update(now);
    bool hasActivity = (buttonManager.getLastEvent() != EventType::NONE);

    timer.update(now, hasActivity);
    coinAcceptor.update(now);

    updateStations(now);
    updateHourglasses(now);
    updateFaults(now);

    outputManager.update(now, getStations(), NUM_STATIONS, getSelectedStation());
}
