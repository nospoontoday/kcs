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
