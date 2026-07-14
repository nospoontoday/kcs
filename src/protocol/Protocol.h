#pragma once

#include <cstdint>
#include "core/ChargingStation.h"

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
    STATION_STATUS   = 0x01,  // Periodic status report (state, time, battery)
    HEARTBEAT        = 0x02,  // Keepalive request
    FLIP_EVENT       = 0x03,  // Hourglass was flipped
    LOW_BATTERY      = 0x04,  // Battery below threshold
    ERROR_REPORT     = 0x05,  // Hourglass encountered an error

    // Cabinet -> Hourglass ------------------------------------------------
    HEARTBEAT_ACK    = 0x10,  // Response to heartbeat
    START_CHARGING   = 0x11,  // Begin charging session
    STOP_CHARGING    = 0x12,  // Stop charging session
    TIME_SYNC        = 0x13,  // Update remaining time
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
// stationIndex refers to the cabinet station the hourglass is paired with.
struct StationStatusPacket {
    uint8_t       stationIndex;
    StationState  state;
    uint16_t      remainingTime;  // Seconds remaining
    uint8_t       batteryLevel;   // 0-100 %
};

// Keepalive — hourglass requests acknowledgment with its uptime.
struct HeartbeatPacket {
    uint32_t uptimeMs;  // Hourglass uptime in milliseconds
};

// Hourglass was flipped (for activity tracking / charging bonus).
struct FlipEventPacket {
    uint8_t stationIndex;
    uint8_t flipCount;  // Total flips since session started
};

// Battery below safe threshold — cabinet should warn user.
struct LowBatteryPacket {
    uint8_t batteryLevel;  // Current level 0-100 %
};

// Hourglass encountered an error — cabinet should update station state.
struct ErrorReportPacket {
    uint8_t stationIndex;
    uint8_t errorCode;  // Error-specific code for diagnostics
};

// ============================================================================
// CABINET -> HOURGLASS PACKETS
// ============================================================================

// Station status broadcast — cabinet reports each station's current state.
// Sent periodically or on state change. Sequence number enables gap detection.
struct StationPacket {
    uint8_t  stationId;
    uint8_t  portState;        // StationState cast to uint8_t
    uint16_t remainingSeconds;
    uint8_t  sequenceNumber;   // Per-station counter, wraps at 255
};

// Cabinet acknowledges heartbeat and shares its own uptime.
// Hourglass uses this to confirm the link is alive.
struct HeartbeatAckPacket {
    uint32_t uptimeMs;  // Cabinet uptime in milliseconds
};

// Cabinet tells hourglass to begin charging.
struct StartChargingPacket {
    uint8_t  stationIndex;
    uint16_t durationSeconds;  // Session duration
};

// Cabinet tells hourglass to stop charging immediately.
struct StopChargingPacket {
    uint8_t stationIndex;
};

// Cabinet synchronizes remaining time to hourglass.
struct TimeSyncPacket {
    uint8_t  stationIndex;
    uint16_t remainingTime;  // Updated seconds remaining
};

// ============================================================================
// CHARGING STATION STRUCTURE
// ============================================================================
// Hourglass-to-station relationships are managed by HourglassManager,
// not stored on the ChargingStation struct. This keeps the relationship
// flexible — hourglasses are portable and can be reassigned at any time.
//
//   struct ChargingStation {
//       int          id;
//       int          ledPin;
//       int          mosfetPin;
//       int          remainingSeconds;
//       StationState state;
//   };
//
// Query: hourglassManager.getHourglassForStation(stationId)
