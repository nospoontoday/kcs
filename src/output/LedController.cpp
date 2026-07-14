#include "output/LedController.h"
#include "core/ChargingPortManager.h"

void LedController::update(unsigned long currentMillis) {
    for (int i = 0; i < NUM_PORTS; ++i) {
        switch (getPortState(i)) {
            case AVAILABLE:
                digitalWrite(getPortLedPin(i), LOW);
                break;
            case SELECTED:
            case WAITING_FOR_PAYMENT:
                digitalWrite(getPortLedPin(i), (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                break;
            case CHARGING:
                if (i == getSelectedPort()) {
                    digitalWrite(getPortLedPin(i), (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                } else {
                    digitalWrite(getPortLedPin(i), HIGH);
                }
                break;
            case FINISHED:
                digitalWrite(getPortLedPin(i), (currentMillis / 100) % 2 == 0 ? HIGH : LOW);
                break;
            case ERROR:
                if ((currentMillis % 1400) < 400 || ((currentMillis % 1400) >= 600 && (currentMillis % 1400) < 1000)) {
                    digitalWrite(getPortLedPin(i), HIGH);
                } else {
                    digitalWrite(getPortLedPin(i), LOW);
                }
                break;
        }
    }
}
