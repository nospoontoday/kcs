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

private:
    enum class State { IDLE, RECEIVING, COMPLETE };

    void onPulse();

    State state;
    int pulseCount;
    unsigned long lastPulseTime;
    Payment completedPayment;

    static volatile int isrPulseCount;
    static void IRAM_ATTR coinISR();
};
