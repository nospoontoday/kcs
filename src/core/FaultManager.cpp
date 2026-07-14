#include "core/FaultManager.h"
#include "hal/Hal.h"
#include <Arduino.h>

static constexpr int MAX_FAULTS = 16;

static FaultRecord faults[MAX_FAULTS];
static int faultCount = 0;

static FaultRecord* findFault(FaultCode code, int stationIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].code == code && faults[i].stationIndex == stationIndex) {
            return &faults[i];
        }
    }
    return nullptr;
}

void reportFault(FaultCode code, int stationIndex) {
    FaultRecord* existing = findFault(code, stationIndex);
    if (existing) {
        existing->timestamp = Hal::millis();
        existing->active = true;
        return;
    }

    if (faultCount >= MAX_FAULTS) {
        Serial.println("[Fault] Fault table full!");
        return;
    }

    FaultRecord& rec = faults[faultCount++];
    rec.code = code;
    rec.stationIndex = stationIndex;
    rec.timestamp = Hal::millis();
    rec.active = true;

    Serial.print("[Fault] Reported: code=");
    Serial.print(static_cast<int>(code));
    Serial.print(" station=");
    Serial.println(stationIndex);
}

void clearFault(FaultCode code, int stationIndex) {
    FaultRecord* rec = findFault(code, stationIndex);
    if (rec) {
        rec->active = false;
    }
}

void clearAllFaults(int stationIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (stationIndex == -1 || faults[i].stationIndex == stationIndex) {
            faults[i].active = false;
        }
    }
}

bool hasFault(FaultCode code, int stationIndex) {
    FaultRecord* rec = findFault(code, stationIndex);
    return rec && rec->active;
}

bool hasAnyFault(int stationIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].active && (stationIndex == -1 || faults[i].stationIndex == stationIndex)) {
            return true;
        }
    }
    return false;
}

int getActiveFaultCount() {
    int count = 0;
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].active) {
            count++;
        }
    }
    return count;
}

void printFaults() {
    Serial.print("[Fault] Active faults: ");
    Serial.println(getActiveFaultCount());
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].active) {
            Serial.print("  code=");
            Serial.print(static_cast<int>(faults[i].code));
            Serial.print(" station=");
            Serial.print(faults[i].stationIndex);
            Serial.print(" age=");
            Serial.print(Hal::millis() - faults[i].timestamp);
            Serial.println("ms");
        }
    }
}

void updateFaults(unsigned long) {
    // Placeholder — will check COMM_TIMEOUT, COIN_ACCEPT_TIMEOUT,
    // HOURGLASS_OFFLINE_TIMEOUT, etc. and call reportFault() when
    // a timeout is detected.
}
