#include "drivers/CoinAcceptorDriver.h"

void CoinAcceptorDriver::begin() {
}

void CoinAcceptorDriver::update(unsigned long) {
}

bool CoinAcceptorDriver::hasPayment() const {
    return false;
}

Payment CoinAcceptorDriver::getPayment() {
    return {0, 0};
}
