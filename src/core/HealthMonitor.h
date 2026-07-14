#pragma once

#include <Arduino.h>
#include <cstdint>
#include "config/FeatureConfig.h"

enum class HealthState : uint8_t {
    Healthy,
    Warning,
    Fault,
    Offline
};

const char* healthStateToString(HealthState state);

int          healthRegister(const char* name, unsigned long heartbeatTimeoutMs);
void         healthHeartbeat(int componentId);
void         healthSetState(int componentId, HealthState state);
HealthState  healthGetState(int componentId);
HealthState  healthGetOverallState();
int          healthGetComponentCount();
const char*  healthGetComponentName(int componentId);
void         healthUpdate(unsigned long currentMillis);
void         healthPrintStatus();
