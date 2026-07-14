#pragma once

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
    unsigned long stateEnteredAt;
};
