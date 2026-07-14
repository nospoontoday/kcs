#pragma once

#include <Arduino.h>

class CoinAcceptorDriver {
public:
    void begin();
    void poll(unsigned long currentMillis);
    int getLastCoinValue() const;
};
