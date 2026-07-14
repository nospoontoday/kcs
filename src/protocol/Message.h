#pragma once

#include <cstdint>
#include "protocol/Protocol.h"

// ============================================================================
// MESSAGE TYPE
// ============================================================================
// Application-level commands exchanged between cabinet and hourglass.
// The transport layer (ESP-NOW) is abstracted away — callers work with
// logical DeviceIds, not MAC addresses.
enum class MessageType : uint8_t {
    PING,           // Hourglass requests keepalive
    ACK,            // Cabinet confirms receipt
    SELECT_STATION, // Cabinet tells hourglass which station it is paired to
    START_TIMER,    // Cabinet tells hourglass to begin countdown
    UPDATE_TIME,    // Cabinet syncs remaining time to hourglass
    STOP_TIMER,     // Cabinet tells hourglass to halt timer
    SLEEP,          // Cabinet tells hourglass to enter low-power mode
    WAKE,           // Cabinet tells hourglass to wake up
    ERROR,          // Either direction — reports a fault
};

// ============================================================================
// MESSAGE STRUCTURE
// ============================================================================
// Shared between cabinet and hourglass firmware.
// The payload union keeps messages small; each type uses only what it needs.
struct Message {
    MessageType type;
    DeviceId    sourceId;       // Logical ID (not MAC address)
    DeviceId    destinationId;  // Logical ID (not MAC address)

    union {
        uint8_t  stationIndex;  // SELECT_STATION, START_TIMER, STOP_TIMER, UPDATE_TIME, ERROR
        uint16_t timeSeconds;   // START_TIMER, UPDATE_TIME
        uint8_t  errorCode;     // ERROR
    } payload;
};

// ============================================================================
// COMMUNICATION INTERFACE — stubs, no ESP-NOW yet
// ============================================================================

// Serialize and queue a message for transmission.
// Returns true on success, false if the transport is not ready.
bool sendMessage(const Message& msg);

// Called when a message is received. Dispatches to the appropriate
// handler based on message type (e.g., state machine, timer, pairing).
void handleMessage(const Message& msg);
