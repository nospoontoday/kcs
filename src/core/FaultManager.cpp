#include "core/FaultManager.h"
#include <Arduino.h>

static constexpr int MAX_FAULTS = 16;

static FaultRecord faults[MAX_FAULTS];
static int faultCount = 0;

static FaultRecord* findFault(FaultCode code, int portIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].code == code && faults[i].portIndex == portIndex) {
            return &faults[i];
        }
    }
    return nullptr;
}

void reportFault(FaultCode code, int portIndex) {
    FaultRecord* existing = findFault(code, portIndex);
    if (existing) {
        existing->timestamp = millis();
        existing->active = true;
        return;
    }

    if (faultCount >= MAX_FAULTS) {
        Serial.println("[Fault] Fault table full!");
        return;
    }

    FaultRecord& rec = faults[faultCount++];
    rec.code = code;
    rec.portIndex = portIndex;
    rec.timestamp = millis();
    rec.active = true;

    Serial.print("[Fault] Reported: code=");
    Serial.print(static_cast<int>(code));
    Serial.print(" port=");
    Serial.println(portIndex);
}

void clearFault(FaultCode code, int portIndex) {
    FaultRecord* rec = findFault(code, portIndex);
    if (rec) {
        rec->active = false;
    }
}

void clearAllFaults(int portIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (portIndex == -1 || faults[i].portIndex == portIndex) {
            faults[i].active = false;
        }
    }
}

bool hasFault(FaultCode code, int portIndex) {
    FaultRecord* rec = findFault(code, portIndex);
    return rec && rec->active;
}

bool hasAnyFault(int portIndex) {
    for (int i = 0; i < faultCount; ++i) {
        if (faults[i].active && (portIndex == -1 || faults[i].portIndex == portIndex)) {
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
            Serial.print(" port=");
            Serial.print(faults[i].portIndex);
            Serial.print(" age=");
            Serial.print(millis() - faults[i].timestamp);
            Serial.println("ms");
        }
    }
}

void checkTimeouts(unsigned long) {
    // Placeholder — will check COMM_TIMEOUT, COIN_ACCEPT_TIMEOUT,
    // HOURGLASS_OFFLINE_TIMEOUT, etc. and call reportFault() when
    // a timeout is detected.
}
