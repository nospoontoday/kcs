#include "drivers/CoinDriver.h"
#include "core/Events.h"
#include "config/TimingConfig.h"
#include "hal/Hal.h"

static CoinDriver* activeInstance = nullptr;

volatile int CoinDriver::isrPulseCount = 0;
volatile unsigned long CoinDriver::lastPulseMicros = 0;

void IRAM_ATTR CoinDriver::coinISR() {
    unsigned long now = micros();
    if (now - lastPulseMicros < COIN_PULSE_DEBOUNCE_US) {
        return;  // ignore contact bounce
    }
    lastPulseMicros = now;
    isrPulseCount++;
}

void CoinDriver::begin() {
    state = State::IDLE;
    pulseCount = 0;
    lastPulseTime = 0;
    powerOnTime = 0;
    completedPayment = {0, 0};
    isrPulseCount = 0;
    lastPulseMicros = 0;
    activeInstance = this;
}

void CoinDriver::begin(int pin) {
    begin();
    pinMode(pin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(pin), coinISR, FALLING);
}

void CoinDriver::update(unsigned long currentMillis) {
    noInterrupts();
    int newPulses = isrPulseCount;
    isrPulseCount = 0;
    interrupts();

    if (newPulses > 0) {
        if (currentMillis - powerOnTime < STARTUP_IGNORE_MS) {
            Serial.println("[COIN] Ignored startup pulse");
            return;
        }
        pulseCount += newPulses;
        lastPulseTime = currentMillis;
        if (state == State::IDLE) {
            state = State::RECEIVING;
        }
        Serial.print("[COIN] Pulse detected, total: ");
        Serial.println(pulseCount);
    }

    if (state == State::RECEIVING) {
        if (currentMillis - lastPulseTime >= COIN_PULSE_TIMEOUT_MS) {
            completedPayment = {pulseCount, pulseCount};
            state = State::COMPLETE;
            processEvent(EventType::COIN_INSERTED);
        }
    }
}

bool CoinDriver::hasPayment() const {
    return state == State::COMPLETE;
}

Payment CoinDriver::getPayment() {
    Payment result = completedPayment;
    completedPayment = {0, 0};
    pulseCount = 0;
    state = State::IDLE;
    return result;
}

void CoinDriver::notifyEnabled() {
    powerOnTime = Hal::millis();
}

void CoinDriver::onPulse() {
    pulseCount++;
    lastPulseTime = Hal::millis();
    if (state == State::IDLE) {
        state = State::RECEIVING;
    }
}
