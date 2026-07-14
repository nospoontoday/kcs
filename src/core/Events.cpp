#include "core/Events.h"
#include "core/StateMachine.h"

void processEvent(EventType event) {
    switch (event) {
        case EventType::BUTTON_CYCLE_PRESSED:
        case EventType::BUTTON_TIMER_PRESSED:
        case EventType::TIMER_TICK:
        case EventType::SELECTION_TIMEOUT:
            updateStateMachine(event);
            break;

        case EventType::CHARGING_STARTED:
            // Reserved for future charging hardware integration.
            break;

        case EventType::CHARGING_STOPPED:
            // Reserved for future charging hardware integration.
            break;

        case EventType::STATION_FINISHED:
            // Reserved for future charging hardware integration.
            break;

        case EventType::COIN_INSERTED:
            // Reserved for future coin acceptor integration.
            break;

        case EventType::INVALID_COIN:
            // Reserved for future coin acceptor integration.
            break;

        case EventType::HOURGLASS_CONNECTED:
            // Reserved for future hourglass integration.
            break;

        case EventType::HOURGLASS_DISCONNECTED:
            // Reserved for future hourglass integration.
            break;

        case EventType::HOURGLASS_FLIPPED:
            // Reserved for future hourglass integration.
            break;

        case EventType::HOURGLASS_LOW_BATTERY:
            // Reserved for future hourglass integration.
            break;

        case EventType::DISPLAY_READY:
            // Reserved for future display integration.
            break;

        case EventType::ESP_NOW_CONNECTED:
            // Reserved for future ESP-NOW integration.
            break;

        case EventType::ESP_NOW_DISCONNECTED:
            // Reserved for future ESP-NOW integration.
            break;

        case EventType::ESP_NOW_MESSAGE:
            // Reserved for future ESP-NOW integration.
            break;

        case EventType::RTC_UPDATED:
            // Reserved for future RTC integration.
            break;

        case EventType::OTA_STARTED:
            // Reserved for future OTA integration.
            break;

        case EventType::OTA_FINISHED:
            // Reserved for future OTA integration.
            break;

        case EventType::SYSTEM_BOOT:
            // Reserved for future system startup integration.
            break;

        case EventType::SYSTEM_ERROR:
            // Reserved for future system error handling.
            break;

        case EventType::NONE:
        default:
            break;
    }
}
