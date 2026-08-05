#include <Arduino.h>
#include <cstring>
#include "drivers/EspNowDriver.h"
#include "protocol/Protocol.h"
#include "config/EspNowConfig.h"
#include "config/HardwareConfig.h"

static constexpr int LED_PIN = 2;

static EspNowDriver espNow;
static unsigned long lastStatusTx = 0;
static unsigned long lastHeartbeatTx = 0;
static uint8_t seq = 0;

static int ledRemainingSeconds = 0;
static unsigned long lastLedTick = 0;

static void sendStationStatus() {
    StationStatusPacket payload;
    payload.stationIndex = 0;
    payload.state = static_cast<StationState>(2);
    payload.remainingTime = 42;
    payload.batteryLevel = 85;

    PacketHeader header;
    header.protocolVersion = PROTOCOL_VERSION;
    header.type = PacketType::STATION_STATUS;
    header.sourceId = HOURGLASS_SELF_ID;
    header.destinationId = CABINET_ID;
    header.payloadSize = sizeof(StationStatusPacket);

    uint8_t txBuf[sizeof(PacketHeader) + sizeof(StationStatusPacket)];
    memcpy(txBuf, &header, sizeof(PacketHeader));
    memcpy(txBuf + sizeof(PacketHeader), &payload, sizeof(StationStatusPacket));

    Serial.print("[HG] TX stationStatus seq=");
    Serial.println(seq++);

    espNow.send(CABINET_ID, txBuf, sizeof(txBuf));
}

static void sendHeartbeat() {
    HeartbeatPacket payload;
    payload.uptimeMs = millis();

    PacketHeader header;
    header.protocolVersion = PROTOCOL_VERSION;
    header.type = PacketType::HEARTBEAT;
    header.sourceId = HOURGLASS_SELF_ID;
    header.destinationId = CABINET_ID;
    header.payloadSize = sizeof(HeartbeatPacket);

    uint8_t txBuf[sizeof(PacketHeader) + sizeof(HeartbeatPacket)];
    memcpy(txBuf, &header, sizeof(PacketHeader));
    memcpy(txBuf + sizeof(PacketHeader), &payload, sizeof(HeartbeatPacket));

    Serial.println("[HG] TX heartbeat");
    espNow.send(CABINET_ID, txBuf, sizeof(txBuf));
}

static void processIncoming() {
    uint8_t buf[COMM_RX_BUFFER_SIZE];
    uint8_t len;
    DeviceId src;

    while (espNow.receive(buf, sizeof(buf), &len, &src)) {
        if (len < sizeof(PacketHeader)) continue;

        PacketHeader hdr;
        memcpy(&hdr, buf, sizeof(PacketHeader));

        Serial.print("[HG] RX from=");
        Serial.print(hdr.sourceId);
        Serial.print(" type=0x");
        Serial.println(static_cast<uint8_t>(hdr.type), HEX);

        switch (hdr.type) {
            case PacketType::STATION_STATUS:
                if (len >= sizeof(PacketHeader) + sizeof(StationPacket)) {
                    StationPacket pkt;
                    memcpy(&pkt, buf + sizeof(PacketHeader), sizeof(pkt));
                    Serial.print("  station=");
                    Serial.print(pkt.stationId);
                    Serial.print(" state=");
                    Serial.print(pkt.portState);
                    Serial.print(" time=");
                    Serial.print(pkt.remainingSeconds);
                    Serial.print(" seq=");
                    Serial.println(pkt.sequenceNumber);

                    if (pkt.stationId == 0) {
                        if (pkt.portState == CHARGING) {
                            digitalWrite(LED_PIN, HIGH);
                            ledRemainingSeconds = pkt.remainingSeconds;
                            lastLedTick = millis();
                        } else if (ledRemainingSeconds > 0) {
                            digitalWrite(LED_PIN, LOW);
                            ledRemainingSeconds = 0;
                        }
                    }
                }
                break;

            case PacketType::HEARTBEAT_ACK:
                if (len >= sizeof(PacketHeader) + sizeof(HeartbeatAckPacket)) {
                    HeartbeatAckPacket pkt;
                    memcpy(&pkt, buf + sizeof(PacketHeader), sizeof(pkt));
                    Serial.print("  cabUptimeMs=");
                    Serial.println(pkt.uptimeMs);
                }
                break;

            default:
                Serial.println("  (unhandled)");
                break;
        }
    }
}

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    Serial.println("\n[HG] Hourglass PoC starting...");
    Serial.print("[HG] Device ID = ");
    Serial.println(HOURGLASS_SELF_ID);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    espNow.begin();
}

void loop() {
    unsigned long now = millis();

    if (now - lastStatusTx >= 5000) {
        lastStatusTx = now;
        sendStationStatus();
    }

    if (now - lastHeartbeatTx >= 10000) {
        lastHeartbeatTx = now;
        sendHeartbeat();
    }

    processIncoming();

    if (ledRemainingSeconds > 0 && now - lastLedTick >= 1000) {
        lastLedTick = now;
        if (--ledRemainingSeconds == 0) {
            digitalWrite(LED_PIN, LOW);
            Serial.println("[HG] LED off (countdown expired)");
        }
    }

    delay(10);
}
