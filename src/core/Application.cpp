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
    : buttonManager(BUTTON_CYCLE_PIN) {}

void Application::begin() {
    Serial.begin(SERIAL_BAUD_RATE);
    Serial.println("System Started. All LEDs OFF.");

    Hal::pinMode(BUTTON_CYCLE_PIN, Hal::InputPullup);
    Hal::pinMode(COIN_ENABLE_PIN, Hal::Output);
    Hal::digitalWrite(COIN_ENABLE_PIN, Hal::High);  // relay OFF — coin acceptor disabled

    initializeStations();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        LedDriver::begin(getStationLedPin(i));
    }

    coinAcceptor.begin(COIN_ACCEPTOR_PIN);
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
        for (int i = 0; i < NUM_STATIONS; ++i) {
            commManager.sendStationStatus(i);
        }
    }, TICK_INTERVAL_MS);

    scheduler.add([this]() {
        outputManager.update(Hal::millis(),
            getStations(), NUM_STATIONS, getSelectedStation());
        healthHeartbeat(healthOutputMgr);

        bool coinNow = (getSelectedStation() != -1 &&
            (getStationState(getSelectedStation()) == WAITING_FOR_PAYMENT ||
             getStationState(getSelectedStation()) == CHARGING));
        if (coinNow && !coinWasEnabled) {
            coinAcceptor.notifyEnabled();
        }
        coinWasEnabled = coinNow;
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
    if (!coinAcceptor.hasPayment()) return;

    Payment p = coinAcceptor.getPayment();
    int seconds = chargeTimeForPulses(p.pulseCount);
    int station = getSelectedStation();

    if (station == -1 || seconds == 0) {
        processEvent(EventType::INVALID_COIN);
        return;
    }

    StationState state = getStationState(station);
    if (state == WAITING_FOR_PAYMENT) {
        processPayment(station, seconds);
        displayStartTimer(getStationRemainingSeconds(station));
    } else if (state == CHARGING) {
        startCharging(station, seconds);
        displayStartTimer(getStationRemainingSeconds(station));
    } else {
        processEvent(EventType::INVALID_COIN);
    }
}
