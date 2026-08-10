#include "comm/CommunicationManager.h"
#include "core/ChargingStationManager.h"
#include "core/HourglassManager.h"
#include <cstring>

void CommunicationManager::begin() {
    for (int i = 0; i < NUM_STATIONS; ++i) {
        stationSequence[i] = 0;
    }
    espNow.begin();
}

void CommunicationManager::update(unsigned long currentMillis) {
    espNow.update(currentMillis);

    uint8_t buffer[COMM_RX_BUFFER_SIZE];
    uint8_t length = 0;
    DeviceId sourceId = UNPAIRED_ID;

    while (espNow.receive(buffer, sizeof(buffer), &length, &sourceId)) {
        if (length < sizeof(PacketHeader)) {
            Serial.print("[Comm] RX too short from=");
            Serial.println(sourceId);
            continue;
        }

        PacketHeader header;
        memcpy(&header, buffer, sizeof(PacketHeader));
        uint8_t payloadLen = length - sizeof(PacketHeader);

        Serial.print("[Comm] RX from=");
        Serial.print(header.sourceId);
        Serial.print(" type=0x");
        Serial.print(static_cast<uint8_t>(header.type), HEX);
        Serial.print(" payloadLen=");
        Serial.println(payloadLen);

        // Auto-register and assign unknown hourglasses
        DeviceId src = header.sourceId;
        if (src != CABINET_ID && src != UNPAIRED_ID) {
            const Hourglass* hg = getHourglass(src);
            if (hg == nullptr) {
                registerHourglass(src);
                Serial.print("[Comm] Auto-registered hourglass id=");
                Serial.println(src);
            }
            if (getStationForHourglass(src) == -1) {
                int freeStation = -1;
                for (int s = 0; s < NUM_STATIONS; ++s) {
                    if (getHourglassForStation(s) == UNPAIRED_ID) {
                        freeStation = s;
                        break;
                    }
                }
                if (freeStation != -1) {
                    assignToStation(src, freeStation);
                }
            }
            if (hg == nullptr || getStationForHourglass(src) != -1) {
                updateLastSeen(src);
                markOnline(src);
            }
        }

        switch (header.type) {
            case PacketType::STATION_STATUS:
                if (payloadLen >= sizeof(StationStatusPacket)) {
                    StationStatusPacket pkt;
                    memcpy(&pkt, buffer + sizeof(PacketHeader), sizeof(pkt));
                    Serial.print("  station=");
                    Serial.print(pkt.stationIndex);
                    Serial.print(" state=");
                    Serial.print(static_cast<uint8_t>(pkt.state));
                    Serial.print(" time=");
                    Serial.print(pkt.remainingTime);
                    Serial.print(" batt=");
                    Serial.println(pkt.batteryLevel);
                    updateBatteryLevel(src, pkt.batteryLevel);
                }
                break;

            case PacketType::HEARTBEAT:
                if (payloadLen >= sizeof(HeartbeatPacket)) {
                    HeartbeatPacket pkt;
                    memcpy(&pkt, buffer + sizeof(PacketHeader), sizeof(pkt));
                    Serial.print("  uptimeMs=");
                    Serial.println(pkt.uptimeMs);
                }
                break;

            default:
                Serial.println("  (unhandled)");
                break;
        }
    }
}

bool CommunicationManager::sendStationStatus(int stationIndex) {
    DeviceId target = getHourglassForStation(stationIndex);
    if (target == UNPAIRED_ID) {
        Serial.print("[Comm] no hourglass at station=");
        Serial.println(stationIndex);
        return false;
    }

    StationPacket payload;
    payload.stationId = stationIndex;
    payload.portState = static_cast<uint8_t>(getStationState(stationIndex));
    payload.remainingSeconds = getStationRemainingSeconds(stationIndex);
    payload.sequenceNumber = stationSequence[stationIndex]++;

    PacketHeader header;
    header.protocolVersion = PROTOCOL_VERSION;
    header.type = PacketType::STATION_STATUS;
    header.sourceId = CABINET_ID;
    header.destinationId = target;
    header.payloadSize = sizeof(StationPacket);

    uint8_t txBuf[sizeof(PacketHeader) + sizeof(StationPacket)];
    memcpy(txBuf, &header, sizeof(PacketHeader));
    memcpy(txBuf + sizeof(PacketHeader), &payload, sizeof(StationPacket));

    Serial.print("[Comm] TX station=");
    Serial.print(payload.stationId);
    Serial.print(" state=");
    Serial.print(payload.portState);
    Serial.print(" time=");
    Serial.print(payload.remainingSeconds);
    Serial.print(" seq=");
    Serial.print(payload.sequenceNumber);
    Serial.print(" to=");
    Serial.println(target);

    return espNow.send(target, txBuf, sizeof(txBuf));
}
