#pragma once

constexpr int NUM_STATIONS = 3;
constexpr int MAX_HOURGLASSES = 8;
constexpr unsigned long SELECTION_TIMEOUT = 5000;

// Fault timeout thresholds (milliseconds)
constexpr unsigned long COMM_TIMEOUT_MS              = 10000;
constexpr unsigned long COIN_ACCEPT_TIMEOUT_MS       = 30000;
constexpr unsigned long HOURGLASS_OFFLINE_TIMEOUT_MS = 15000;

// Coin acceptor pulse timeout (milliseconds)
constexpr unsigned long COIN_PULSE_TIMEOUT_MS = 200;
