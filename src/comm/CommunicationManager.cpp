#include "comm/CommunicationManager.h"
#include "core/ChargingStationManager.h"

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

    if (espNow.receive(buffer, sizeof(buffer), &length, &sourceId)) {
        Serial.print("[Comm] RX from=");
        Serial.print(sourceId);
        Serial.print(" len=");
        Serial.println(length);
    }
}

bool CommunicationManager::sendStationStatus(int stationIndex) {
    StationPacket pkt;
    pkt.stationId = stationIndex;
    pkt.portState = static_cast<uint8_t>(getStationState(stationIndex));
    pkt.remainingSeconds = getStationRemainingSeconds(stationIndex);
    pkt.sequenceNumber = stationSequence[stationIndex]++;

    Serial.print("[Comm] TX station=");
    Serial.print(pkt.stationId);
    Serial.print(" state=");
    Serial.print(pkt.portState);
    Serial.print(" time=");
    Serial.print(pkt.remainingSeconds);
    Serial.print(" seq=");
    Serial.println(pkt.sequenceNumber);

    return espNow.send(CABINET_ID, reinterpret_cast<const uint8_t*>(&pkt), sizeof(StationPacket));
}
