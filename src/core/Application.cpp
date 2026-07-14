#include "core/Application.h"
#include "config/HardwareConfig.h"
#include "config/TimingConfig.h"
#include "config/FeatureConfig.h"
#include "core/ChargingStationManager.h"
#include "core/Events.h"
#include "core/FaultManager.h"
#include "core/HealthMonitor.h"
#include "core/HourglassManager.h"
#include "hal/Hal.h"
#include "drivers/LedDriver.h"
#include "output/DisplayManager.h"
#include "console/ConsoleCommands.h"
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
    storage.begin();

    displayManagerBegin();

    consoleManager.begin(&serialTransport);
    consoleManager.registerCommand("help", "List available commands",
        [this](const char*) { cmdHelp(consoleManager); });
    consoleManager.registerCommand("status", "Show station status",
        [this](const char*) { cmdStatus(consoleManager); });
    consoleManager.registerCommand("health", "Show component health",
        [this](const char*) { cmdHealth(consoleManager); });
    consoleManager.registerCommand("version", "Show firmware version",
        [this](const char*) { cmdVersion(consoleManager); });
    consoleManager.registerCommand("uptime", "Show uptime",
        [this](const char*) { cmdUptime(consoleManager); });

    healthBtnMgr    = healthRegister("ButtonManager", DEFAULT_HEARTBEAT_TIMEOUT_MS);
    healthTimer     = healthRegister("Timer", DEFAULT_HEARTBEAT_TIMEOUT_MS);
    healthCoinDrv   = healthRegister("CoinDriver", DEFAULT_HEARTBEAT_TIMEOUT_MS);
    healthCommMgr   = healthRegister("CommManager", DEFAULT_HEARTBEAT_TIMEOUT_MS);
    healthOutputMgr = healthRegister("OutputManager", DEFAULT_HEARTBEAT_TIMEOUT_MS);

    scheduler.add([this]() {
        buttonManager.update(Hal::millis());
        healthHeartbeat(healthBtnMgr);
    }, 5);

    scheduler.add([this]() {
        coinAcceptor.update(Hal::millis());
        healthHeartbeat(healthCoinDrv);
    }, 5);

    scheduler.add([this]() {
        timer.update(Hal::millis(),
            buttonManager.getLastEvent() != EventType::NONE);
        healthHeartbeat(healthTimer);
    }, TICK_INTERVAL_MS);

    scheduler.add([this]() {
        processCoinPayments();
    }, 5);

    scheduler.add([this]() {
        updateStations(Hal::millis());
    }, TICK_INTERVAL_MS);

    scheduler.add([this]() {
        updateHourglasses(Hal::millis());
    }, TICK_INTERVAL_MS);

    scheduler.add([this]() {
        updateFaults(Hal::millis());
    }, TICK_INTERVAL_MS);

    scheduler.add([this]() {
        commManager.update(Hal::millis());
        healthHeartbeat(healthCommMgr);
    }, 100);

    scheduler.add([this]() {
        outputManager.update(Hal::millis(),
            getStations(), NUM_STATIONS, getSelectedStation());
        healthHeartbeat(healthOutputMgr);
    }, 20);

    scheduler.add([this]() {
        healthUpdate(Hal::millis());
        healthPrintStatus();
    }, HEALTH_CHECK_INTERVAL_MS);

    scheduler.add([this]() {
        consoleManager.update();
    }, 10);
}

void Application::update() {
    scheduler.run();
}

void Application::processCoinPayments() {
    if (coinAcceptor.hasPayment()) {
        Payment p = coinAcceptor.getPayment();
        int station = getSelectedStation();
        if (station != -1 && getStationState(station) == WAITING_FOR_PAYMENT) {
            processPayment(station, p.amount);
        } else {
            processEvent(EventType::INVALID_COIN);
        }
    }
}
