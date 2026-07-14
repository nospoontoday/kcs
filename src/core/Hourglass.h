#pragma once

#include <cstdint>
#include <Arduino.h>

struct Hourglass {
    uint8_t      id;
    int          assignedStationId;  // -1 if unassigned
    bool         online;
    uint8_t      batteryLevel;      // 0-100
    unsigned long lastSeen;         // millis() timestamp
    uint16_t     firmwareVersion;   // placeholder, e.g. 0x0100 = v1.0.0
};
