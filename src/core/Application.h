#pragma once

#include "core/Timer.h"
#include "input/ButtonManager.h"
#include "drivers/CoinDriver.h"
#include "comm/CommunicationManager.h"
#include "output/OutputManager.h"

class Application {
public:
    Application();
    void begin();
    void update();

private:
    Timer               timer;
    ButtonManager       buttonManager;
    CoinDriver          coinAcceptor;
    CommunicationManager commManager;
    OutputManager       outputManager;
};
