#pragma once

#include <cstdint>

enum class FaultCode : uint8_t {
    NONE = 0,
    COMM_TIMEOUT,           // Hourglass stopped responding
    COIN_ACCEPT_TIMEOUT,    // Coin acceptor not responding
    RTC_UNAVAILABLE,        // RTC module unreachable
    HOURGLASS_OFFLINE,      // Paired hourglass went offline
    CHARGING_COMPLETED,     // Charging session finished (status event)
    CHARGING_ABORTED,       // Charging interrupted unexpectedly
    HARDWARE_ERROR,         // Generic hardware failure
};

struct FaultRecord {
    FaultCode     code;
    int           stationIndex;  // -1 for system-wide faults
    unsigned long timestamp;     // millis() when reported
    bool          active;
};

void reportFault(FaultCode code, int stationIndex = -1);
void clearFault(FaultCode code, int stationIndex = -1);
void clearAllFaults(int stationIndex = -1);
bool hasFault(FaultCode code, int stationIndex = -1);
bool hasAnyFault(int stationIndex = -1);
int  getActiveFaultCount();
void printFaults();

void checkTimeouts(unsigned long currentMillis);
