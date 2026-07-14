#include <Arduino.h>

#include "config/Config.h"
#include "config/Pins.h"
#include "core/ChargingStationManager.h"
#include "core/Events.h"
#include "core/FaultManager.h"
#include "core/Timer.h"
#include "drivers/CoinAcceptorDriver.h"
#include "input/ButtonManager.h"
#include "output/OutputManager.h"

Timer timer;
ButtonManager buttonManager(BUTTON_CYCLE_PIN, BUTTON_TIMER_PIN);
OutputManager outputManager;
CoinAcceptorDriver coinAcceptor;

void processEvents(unsigned long currentMillis) {
    buttonManager.poll(currentMillis);
    if (buttonManager.getLastEvent() != EventType::NONE) {
        timer.resetInteractionTime(currentMillis);
    }

    coinAcceptor.update(currentMillis);
    if (coinAcceptor.hasPayment()) {
        Payment payment = coinAcceptor.getPayment();
        Serial.print("[Coin] Payment: amount=");
        Serial.print(payment.amount);
        Serial.print(" pulses=");
        Serial.println(payment.pulseCount);
    }
}

void updateTimers(unsigned long currentMillis) {
    if (timer.shouldTick(currentMillis)) {
        timer.markTicked(currentMillis);
        processEvent(EventType::TIMER_TICK);
    }

    if (getSelectedStation() != -1 && timer.isSelectionTimedOut(currentMillis)) {
        processEvent(EventType::SELECTION_TIMEOUT);
    }

    checkTimeouts(currentMillis);
}

void updateOutputs(unsigned long currentMillis) {
    outputManager.updateOutputs(currentMillis, getStations(), NUM_STATIONS, getSelectedStation());
}

void setup() {
    Serial.begin(9600);
    Serial.println("System Started. All LEDs OFF.");

    pinMode(BUTTON_CYCLE_PIN, INPUT_PULLUP);
    pinMode(BUTTON_TIMER_PIN, INPUT_PULLUP);

    initializeStations();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        pinMode(getStationLedPin(i), OUTPUT);
    }
}

void loop() {
    unsigned long currentMillis = millis();
    processEvents(currentMillis);
    updateTimers(currentMillis);
    updateOutputs(currentMillis);
}
