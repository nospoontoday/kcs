#pragma once

#include <cstdint>
#include "config/FeatureConfig.h"
#include "protocol/Protocol.h"

constexpr uint8_t ESP_NOW_CHANNEL = 1;

// ============================================================================
// PEER MAC ADDRESS TABLE
// ============================================================================
// Replace the placeholder MACs below with your actual ESP32 MAC addresses.
//   - Cabinet: the main unit (this firmware)
//   - Hourglass N: peripheral N
//
// To find a board's MAC, upload and run:
//   Serial.println(WiFi.macAddress());
//
// The hourglass firmware (separate project) expects id=1 to have the MAC below
// and prints a warning if its own MAC differs — update this table to match the
// real hourglass MAC if needed.
// ============================================================================

// === CABINET CONFIGURATION ===
static constexpr DeviceId PEER_IDS[] = {
    1,  // Hourglass 1
    2,  // Hourglass 2
    3,  // Hourglass 3
    4,  // Hourglass 4
    5,  // Hourglass 5
    6,  // Hourglass 6
    7,  // Hourglass 7
    8,  // Hourglass 8
};
static constexpr uint8_t  PEER_MACS[][6] = {
    {0x20, 0x50, 0x0D, 0x08, 0x25, 0x90},  // Hourglass 1 MAC
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 2 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 3 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 4 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 5 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 6 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 7 (unused)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},  // Hourglass 8 (unused)
};
constexpr int NUM_PEERS = sizeof(PEER_IDS) / sizeof(PEER_IDS[0]);
