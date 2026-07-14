#include "drivers/CoinDriver.h"
#include "core/Events.h"
#include "config/TimingConfig.h"
#include "hal/Hal.h"

void CoinDriver::begin() {
    state = State::IDLE;
    pulseCount = 0;
    lastPulseTime = 0;
    completedPayment = {0, 0};
}

void CoinDriver::update(unsigned long currentMillis) {
    if (state == State::RECEIVING) {
        if (currentMillis - lastPulseTime >= COIN_PULSE_TIMEOUT_MS) {
            completedPayment = {pulseCount, pulseCount};
            state = State::COMPLETE;
            processEvent(EventType::COIN_INSERTED);
        }
    }
}

void CoinDriver::simulatePulse() {
    onPulse();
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

void CoinDriver::onPulse() {
    pulseCount++;
    lastPulseTime = Hal::millis();
    if (state == State::IDLE) {
        state = State::RECEIVING;
    }
}
