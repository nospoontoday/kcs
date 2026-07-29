#pragma once

#include "core/EventBus.h"
#include "core/Timer.h"
#include "input/ButtonManager.h"
#include "drivers/CoinDriver.h"
#include "comm/CommunicationManager.h"
#include "output/OutputManager.h"
#include "scheduler/TaskScheduler.h"
#include "storage/StorageService.h"
#include "console/ConsoleManager.h"
#include "console/SerialTransport.h"

class Application {
public:
    Application();
    void begin();
    void update();

private:
    void processCoinPayments();

    EventBus            eventBus;
    Timer               timer;
    ButtonManager       buttonManager;
    CoinDriver          coinAcceptor;
    CommunicationManager commManager;
    OutputManager       outputManager;
    TaskScheduler       scheduler;
    StorageService      storage;
    ConsoleManager      consoleManager;
    SerialTransport     serialTransport;

    int healthBtnMgr;
    int healthTimer;
    int healthCoinDrv;
    int healthCommMgr;
    int healthOutputMgr;

    bool coinWasEnabled = false;
};
