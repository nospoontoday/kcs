#include "protocol/Message.h"
#include <Arduino.h>

bool sendMessage(const Message&) {
    Serial.println("[Comm] sendMessage: not implemented");
    return false;
}

void handleMessage(const Message& msg) {
    switch (msg.type) {
        case MessageType::PING:
            Serial.println("[Comm] PING received");
            break;
        case MessageType::ACK:
            Serial.println("[Comm] ACK received");
            break;
        case MessageType::SELECT_STATION:
            Serial.println("[Comm] SELECT_STATION received");
            break;
        case MessageType::START_TIMER:
            Serial.println("[Comm] START_TIMER received");
            break;
        case MessageType::UPDATE_TIME:
            Serial.println("[Comm] UPDATE_TIME received");
            break;
        case MessageType::STOP_TIMER:
            Serial.println("[Comm] STOP_TIMER received");
            break;
        case MessageType::SLEEP:
            Serial.println("[Comm] SLEEP received");
            break;
        case MessageType::WAKE:
            Serial.println("[Comm] WAKE received");
            break;
        case MessageType::ERROR:
            Serial.println("[Comm] ERROR received");
            break;
    }
}
