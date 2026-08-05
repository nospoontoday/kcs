#pragma once

// ============================================================================
// SYSTEM TICK
// ============================================================================
constexpr unsigned long TICK_INTERVAL_MS = 1000;

// ============================================================================
// USER INTERACTION
// ============================================================================
constexpr unsigned long SELECTION_TIMEOUT_MS = 5000;
constexpr unsigned long BUTTON_DEBOUNCE_MS   = 50;

// ============================================================================
// COIN ACCEPTOR
// ============================================================================
constexpr unsigned long COIN_PULSE_TIMEOUT_MS = 200;
constexpr unsigned long COIN_PULSE_DEBOUNCE_US = 20000;  // filter contact bounce

// ============================================================================
// FAULT DETECTION TIMEOUTS
// ============================================================================
constexpr unsigned long COMM_TIMEOUT_MS              = 10000;
constexpr unsigned long COIN_ACCEPT_TIMEOUT_MS       = 30000;
constexpr unsigned long HOURGLASS_OFFLINE_TIMEOUT_MS = 15000;

// ============================================================================
// LED BLINK PATTERNS
// ============================================================================
constexpr unsigned long LED_BLINK_SLOW_MS    = 500;   // SELECTED, WAITING, CHARGING(selected)
constexpr unsigned long LED_BLINK_FAST_MS    = 100;   // FINISHED
constexpr unsigned long LED_ERROR_PERIOD_MS  = 1400;  // ERROR pattern total period
constexpr unsigned long LED_ERROR_PULSE_MS   = 400;   // each ON pulse width
constexpr unsigned long LED_ERROR_GAP_OFFSET = 600;   // second pulse starts at this offset

// ============================================================================
// HEALTH MONITORING
// ============================================================================
constexpr unsigned long HEALTH_CHECK_INTERVAL_MS     = 5000;
constexpr unsigned long DEFAULT_HEARTBEAT_TIMEOUT_MS = 10000;
