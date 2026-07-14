#pragma once

#include "core/Timer.h"
#include "input/ButtonManager.h"
#include "drivers/CoinAcceptorDriver.h"
#include "output/OutputManager.h"

class Application {
public:
    Application();
    void begin();
    void update();

private:
    Timer               timer;
    ButtonManager       buttonManager;
    CoinAcceptorDriver  coinAcceptor;
    OutputManager       outputManager;
};
