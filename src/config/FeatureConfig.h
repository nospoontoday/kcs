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
constexpr int CHARGE_TIME_PER_COIN_S = 60;  // seconds granted per coin/button press
