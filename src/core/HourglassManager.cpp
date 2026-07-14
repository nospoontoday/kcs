#include "core/HourglassManager.h"
#include "config/FeatureConfig.h"
#include "config/TimingConfig.h"
#include "protocol/Protocol.h"
#include "hal/Hal.h"
#include <Arduino.h>

static Hourglass hourglasses[MAX_HOURGLASSES];
static int hourglassCount = 0;

static int findIndexById(uint8_t id) {
    for (int i = 0; i < hourglassCount; ++i) {
        if (hourglasses[i].id == id) {
            return i;
        }
    }
    return -1;
}

void registerHourglass(uint8_t id) {
    if (findIndexById(id) != -1) {
        return;
    }
    if (hourglassCount >= MAX_HOURGLASSES) {
        Serial.println("[Hourglass] Table full!");
        return;
    }

    Hourglass& h = hourglasses[hourglassCount++];
    h.id = id;
    h.assignedStationId = -1;
    h.online = false;
    h.batteryLevel = 0;
    h.lastSeen = 0;
    h.firmwareVersion = 0;

    Serial.print("[Hourglass] Registered id=");
    Serial.println(id);
}

void unregisterHourglass(uint8_t id) {
    int idx = findIndexById(id);
    if (idx == -1) {
        return;
    }

    Serial.print("[Hourglass] Unregistered id=");
    Serial.println(id);

    for (int i = idx; i < hourglassCount - 1; ++i) {
        hourglasses[i] = hourglasses[i + 1];
    }
    --hourglassCount;
}

bool assignToStation(uint8_t hourglassId, int stationId) {
    int idx = findIndexById(hourglassId);
    if (idx == -1) {
        return false;
    }

    // Unassign any hourglass currently at this station
    for (int i = 0; i < hourglassCount; ++i) {
        if (hourglasses[i].assignedStationId == stationId) {
            hourglasses[i].assignedStationId = -1;
        }
    }

    // Unassign this hourglass from any previous station
    hourglasses[idx].assignedStationId = stationId;

    Serial.print("[Hourglass] Assigned id=");
    Serial.print(hourglassId);
    Serial.print(" to station=");
    Serial.println(stationId);

    return true;
}

void unassignFromStation(uint8_t hourglassId) {
    int idx = findIndexById(hourglassId);
    if (idx == -1) {
        return;
    }
    hourglasses[idx].assignedStationId = -1;
}

void unassignStation(int stationId) {
    for (int i = 0; i < hourglassCount; ++i) {
        if (hourglasses[i].assignedStationId == stationId) {
            hourglasses[i].assignedStationId = -1;
        }
    }
}

uint8_t getHourglassForStation(int stationId) {
    for (int i = 0; i < hourglassCount; ++i) {
        if (hourglasses[i].assignedStationId == stationId) {
            return hourglasses[i].id;
        }
    }
    return UNPAIRED_ID;
}

int getStationForHourglass(uint8_t hourglassId) {
    int idx = findIndexById(hourglassId);
    if (idx == -1) {
        return -1;
    }
    return hourglasses[idx].assignedStationId;
}

const Hourglass* getHourglasses() {
    return hourglasses;
}

const Hourglass* getHourglass(uint8_t id) {
    int idx = findIndexById(id);
    if (idx == -1) {
        return nullptr;
    }
    return &hourglasses[idx];
}

int getRegisteredCount() {
    return hourglassCount;
}

void markOnline(uint8_t id) {
    int idx = findIndexById(id);
    if (idx != -1) {
        hourglasses[idx].online = true;
    }
}

void markOffline(uint8_t id) {
    int idx = findIndexById(id);
    if (idx != -1) {
        hourglasses[idx].online = false;
    }
}

void updateBatteryLevel(uint8_t id, uint8_t level) {
    int idx = findIndexById(id);
    if (idx != -1) {
        hourglasses[idx].batteryLevel = level;
    }
}

void updateLastSeen(uint8_t id) {
    int idx = findIndexById(id);
    if (idx != -1) {
        hourglasses[idx].lastSeen = Hal::millis();
    }
}

void updateHourglasses(unsigned long currentMillis) {
    for (int i = 0; i < hourglassCount; ++i) {
        if (hourglasses[i].online &&
            hourglasses[i].lastSeen > 0 &&
            currentMillis - hourglasses[i].lastSeen > HOURGLASS_OFFLINE_TIMEOUT_MS) {
            hourglasses[i].online = false;
            Serial.print("[Hourglass] id=");
            Serial.print(hourglasses[i].id);
            Serial.println(" marked offline (timeout)");
        }
    }
}
