#pragma once

enum StationState {
    AVAILABLE,
    SELECTED,
    WAITING_FOR_PAYMENT,
    CHARGING,
    FINISHED,
    ERROR
};

struct ChargingStation {
    int id;
    int ledPin;
    int relayPin;
    int remainingSeconds;
    StationState state;
    unsigned long stateEnteredAt;
    bool powerEnabled;
};
