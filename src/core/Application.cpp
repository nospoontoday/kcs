#include "core/Application.h"
#include "config/HardwareConfig.h"
#include "config/FeatureConfig.h"
#include "core/ChargingStationManager.h"
#include "core/Events.h"
#include "core/FaultManager.h"
#include "core/HourglassManager.h"
#include "hal/Hal.h"
#include "drivers/LedDriver.h"
#include <Arduino.h>

Application::Application()
    : buttonManager(BUTTON_CYCLE_PIN, BUTTON_TIMER_PIN) {}

void Application::begin() {
    Serial.begin(SERIAL_BAUD_RATE);
    Serial.println("System Started. All LEDs OFF.");

    Hal::pinMode(BUTTON_CYCLE_PIN, Hal::InputPullup);
    Hal::pinMode(BUTTON_TIMER_PIN, Hal::InputPullup);

    initializeStations();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        LedDriver::begin(getStationLedPin(i));
    }

    coinAcceptor.begin();
    commManager.begin();
}

void Application::update() {
    unsigned long now = Hal::millis();

    buttonManager.update(now);
    bool hasActivity = (buttonManager.getLastEvent() != EventType::NONE);

    timer.update(now, hasActivity);
    coinAcceptor.update(now);

    if (coinAcceptor.hasPayment()) {
        Payment p = coinAcceptor.getPayment();
        int station = getSelectedStation();
        if (station != -1 && getStationState(station) == WAITING_FOR_PAYMENT) {
            processPayment(station, p.amount);
        } else {
            processEvent(EventType::INVALID_COIN);
        }
    }

    updateStations(now);
    updateHourglasses(now);
    updateFaults(now);

    commManager.update(now);

    outputManager.update(now, getStations(), NUM_STATIONS, getSelectedStation());
}
