#pragma once

#include <Arduino.h>

struct Payment {
    int amount;       // Credit value in seconds of charging time
    int pulseCount;   // Raw pulse count from coin acceptor hardware
};

class CoinAcceptorDriver {
public:
    void begin();
    void update(unsigned long currentMillis);
    bool hasPayment() const;
    Payment getPayment();
};
