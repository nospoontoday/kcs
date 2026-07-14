#include "core/HealthMonitor.h"
#include "hal/Hal.h"

struct ComponentHealth {
    const char*   name;
    HealthState   state;
    unsigned long lastHeartbeatMs;
    unsigned long heartbeatTimeoutMs;
};

static ComponentHealth components[MAX_HEALTH_COMPONENTS];
static int componentCount = 0;

const char* healthStateToString(HealthState state) {
    switch (state) {
        case HealthState::Healthy:  return "Healthy";
        case HealthState::Warning:  return "Warning";
        case HealthState::Fault:    return "Fault";
        case HealthState::Offline:  return "Offline";
        default:                    return "Unknown";
    }
}

int healthRegister(const char* name, unsigned long heartbeatTimeoutMs) {
    if (componentCount >= MAX_HEALTH_COMPONENTS) return -1;
    int id = componentCount++;
    components[id].name               = name;
    components[id].state              = HealthState::Healthy;
    components[id].lastHeartbeatMs    = 0;
    components[id].heartbeatTimeoutMs = heartbeatTimeoutMs;

    Serial.print("[Health] Registered: ");
    Serial.println(name);
    return id;
}

void healthHeartbeat(int componentId) {
    if (componentId < 0 || componentId >= componentCount) return;
    components[componentId].lastHeartbeatMs = Hal::millis();
    if (components[componentId].state == HealthState::Offline) {
        components[componentId].state = HealthState::Healthy;
    }
}

void healthSetState(int componentId, HealthState state) {
    if (componentId < 0 || componentId >= componentCount) return;
    components[componentId].state = state;
}

HealthState healthGetState(int componentId) {
    if (componentId < 0 || componentId >= componentCount) return HealthState::Offline;
    return components[componentId].state;
}

HealthState healthGetOverallState() {
    HealthState overall = HealthState::Healthy;
    for (int i = 0; i < componentCount; ++i) {
        if (components[i].state == HealthState::Offline) return HealthState::Offline;
        if (components[i].state == HealthState::Fault)   return HealthState::Fault;
        if (components[i].state == HealthState::Warning && overall == HealthState::Healthy) {
            overall = HealthState::Warning;
        }
    }
    return overall;
}

int healthGetComponentCount() {
    return componentCount;
}

const char* healthGetComponentName(int componentId) {
    if (componentId < 0 || componentId >= componentCount) return "?";
    return components[componentId].name;
}

void healthUpdate(unsigned long currentMillis) {
    for (int i = 0; i < componentCount; ++i) {
        if (components[i].lastHeartbeatMs == 0) continue;
        if (currentMillis - components[i].lastHeartbeatMs > components[i].heartbeatTimeoutMs) {
            components[i].state = HealthState::Offline;
        }
    }
}

void healthPrintStatus() {
    Serial.print("[Health] Overall: ");
    Serial.println(healthStateToString(healthGetOverallState()));
    for (int i = 0; i < componentCount; ++i) {
        Serial.print("  ");
        Serial.print(components[i].name);
        Serial.print(": ");
        Serial.println(healthStateToString(components[i].state));
    }
}
