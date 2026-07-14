#pragma once

#include <cstdint>
#include "core/Port.h"

// ============================================================================
// PROTOCOL VERSION
// ============================================================================
// Increment when packet format changes. Both sides must match or reject.
constexpr uint8_t PROTOCOL_VERSION = 1;

// ============================================================================
// DEVICE IDENTIFIERS
// ============================================================================
using DeviceId = uint8_t;

constexpr DeviceId CABINET_ID  = 0;  // Main cabinet is always ID 0
constexpr DeviceId UNPAIRED_ID = 0;  // Unpaired hourglass / display

// ============================================================================
// PACKET TYPE ENUM
// ============================================================================
enum class PacketType : uint8_t {
    // Hourglass -> Cabinet -----------------------------------------------
    PORT_STATUS    = 0x01,  // Periodic status report (state, time, battery)
    HEARTBEAT      = 0x02,  // Keepalive request
    FLIP_EVENT     = 0x03,  // Hourglass was flipped
    LOW_BATTERY    = 0x04,  // Battery below threshold
    ERROR_REPORT   = 0x05,  // Hourglass encountered an error

    // Cabinet -> Hourglass ------------------------------------------------
    HEARTBEAT_ACK  = 0x10,  // Response to heartbeat
    START_CHARGING = 0x11,  // Begin charging session
    STOP_CHARGING  = 0x12,  // Stop charging session
    TIME_SYNC      = 0x13,  // Update remaining time
};

// ============================================================================
// PACKET HEADER — present in every transmission
// ============================================================================
struct PacketHeader {
    uint8_t     protocolVersion;
    PacketType  type;
    DeviceId    sourceId;       // Device that sent this packet
    DeviceId    destinationId;  // Device this packet is intended for
    uint8_t     payloadSize;    // Bytes following this header
};

// ============================================================================
// HOURGLASS -> CABINET PACKETS
// ============================================================================

// Sent periodically by each hourglass to report its current state.
// portIndex refers to the cabinet port the hourglass is paired with.
struct PortStatusPacket {
    uint8_t    portIndex;
    PortState  state;
    uint16_t   remainingTime;  // Seconds remaining
    uint8_t    batteryLevel;   // 0-100 %
};

// Keepalive — hourglass requests acknowledgment with its uptime.
struct HeartbeatPacket {
    uint32_t uptimeMs;  // Hourglass uptime in milliseconds
};

// Hourglass was flipped (for activity tracking / charging bonus).
struct FlipEventPacket {
    uint8_t portIndex;
    uint8_t flipCount;  // Total flips since session started
};

// Battery below safe threshold — cabinet should warn user.
struct LowBatteryPacket {
    uint8_t batteryLevel;  // Current level 0-100 %
};

// Hourglass encountered an error — cabinet should update port state.
struct ErrorReportPacket {
    uint8_t portIndex;
    uint8_t errorCode;  // Error-specific code for diagnostics
};

// ============================================================================
// CABINET -> HOURGLASS PACKETS
// ============================================================================

// Cabinet acknowledges heartbeat and shares its own uptime.
// Hourglass uses this to confirm the link is alive.
struct HeartbeatAckPacket {
    uint32_t uptimeMs;  // Cabinet uptime in milliseconds
};

// Cabinet tells hourglass to begin charging.
struct StartChargingPacket {
    uint8_t  portIndex;
    uint16_t durationSeconds;  // Session duration
};

// Cabinet tells hourglass to stop charging immediately.
struct StopChargingPacket {
    uint8_t portIndex;
};

// Cabinet synchronizes remaining time to hourglass.
struct TimeSyncPacket {
    uint8_t  portIndex;
    uint16_t remainingTime;  // Updated seconds remaining
};

// ============================================================================
// FUTURE PORT STRUCTURE (not yet implemented)
// ============================================================================
// The Port struct will eventually carry paired device identifiers:
//
//   struct Port {
//       int          ledPin;
//       int          remainingTime;
//       PortState    state;
//       DeviceId     pairedHourglassId;  // ESP-NOW peer or UNPAIRED_ID
//       DeviceId     pairedDisplayId;    // ESP-NOW peer or UNPAIRED_ID
//   };
//
// These replace naive index-based references with real device identity,
// making pairing, replacement, and diagnostics straightforward.
// MAC addresses (6 bytes each) can be stored in a separate lookup table
// keyed by DeviceId to avoid bloating the Port struct.
