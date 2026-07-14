#pragma once

#include "config/Config.h"

enum PortState {
    AVAILABLE,
    SELECTED,
    WAITING_FOR_PAYMENT,
    CHARGING,
    FINISHED,
    ERROR
};

struct Port {
    int ledPin;
    int remainingTime;
    PortState state;
};

extern Port ports[NUM_PORTS];
extern int selectedPort;

void initializePorts();
bool isSelectablePortState(PortState state);
int findNextSelectablePort(int startIndex);
