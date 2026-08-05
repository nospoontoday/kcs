#pragma once

#include <Arduino.h>

struct Payment {
    int amount;
    int pulseCount;
};

class CoinDriver {
public:
    void begin();
    void begin(int pin);
    void update(unsigned long currentMillis);

    bool hasPayment() const;
    Payment getPayment();

    void notifyEnabled();

    static constexpr unsigned long STARTUP_IGNORE_MS = 500;

private:
    enum class State { IDLE, RECEIVING, COMPLETE };

    void onPulse();

    State state;
    int pulseCount;
    unsigned long lastPulseTime;
    unsigned long powerOnTime = 0;
    Payment completedPayment;

    static volatile int isrPulseCount;
    static volatile unsigned long lastPulseMicros;
    static void IRAM_ATTR coinISR();
};
