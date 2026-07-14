#pragma once

#include "core/Timer.h"
#include "input/ButtonManager.h"
#include "drivers/CoinDriver.h"
#include "output/OutputManager.h"

class Application {
public:
    Application();
    void begin();
    void update();

private:
    Timer               timer;
    ButtonManager       buttonManager;
    CoinDriver           coinAcceptor;
    OutputManager       outputManager;
};
