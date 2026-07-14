#include "core/Application.h"
#include "config/Config.h"
#include "config/Pins.h"
#include "core/ChargingStationManager.h"
#include "core/Events.h"
#include "core/FaultManager.h"
#include "core/HourglassManager.h"
#include "hal/Gpio.h"
#include "drivers/LedDriver.h"
#include <Arduino.h>

Application::Application()
    : buttonManager(BUTTON_CYCLE_PIN, BUTTON_TIMER_PIN) {}

void Application::begin() {
    Serial.begin(9600);
    Serial.println("System Started. All LEDs OFF.");

    Gpio::pinMode(BUTTON_CYCLE_PIN, Gpio::InputPullup);
    Gpio::pinMode(BUTTON_TIMER_PIN, Gpio::InputPullup);

    initializeStations();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        LedDriver::begin(getStationLedPin(i));
    }

    coinAcceptor.begin();
    commManager.begin();
}

void Application::update() {
    unsigned long now = millis();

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
