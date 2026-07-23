#pragma once

// ============================================================================
// SYSTEM CAPACITY
// ============================================================================
constexpr int NUM_STATIONS          = 3;
constexpr int MAX_HOURGLASSES       = 8;
constexpr int MAX_FAULTS            = 16;
constexpr int MAX_EVENT_SUBSCRIPTIONS = 16;
constexpr int MAX_SCHEDULED_TASKS   = 16;
constexpr int MAX_HEALTH_COMPONENTS = 16;
constexpr int MAX_CONSOLE_COMMANDS  = 16;

// ============================================================================
// CHARGING BEHAVIOR
// ============================================================================
constexpr int CHARGE_TIME_1_PESO_S = 60;   // 1 pulse  = ₱1 = 1 minute
constexpr int CHARGE_TIME_5_PESO_S = 300;  // 5 pulses = ₱5 = 5 minutes

inline int chargeTimeForPulses(int pulses) {
    switch (pulses) {
        case 1: return CHARGE_TIME_1_PESO_S;
        case 5: return CHARGE_TIME_5_PESO_S;
        default: return 0;  // reject unknown denominations
    }
}
