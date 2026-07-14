#include "output/LedController.h"
#include "drivers/LedDriver.h"
#include "config/TimingConfig.h"

void LedController::update(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation) {
    for (int i = 0; i < numStations; ++i) {
        switch (stations[i].state) {
            case AVAILABLE:
                LedDriver::write(stations[i].ledPin, false);
                break;
            case SELECTED:
            case WAITING_FOR_PAYMENT:
                LedDriver::write(stations[i].ledPin, (currentMillis / LED_BLINK_SLOW_MS) % 2 == 0);
                break;
            case CHARGING:
                if (i == selectedStation) {
                    LedDriver::write(stations[i].ledPin, (currentMillis / LED_BLINK_SLOW_MS) % 2 == 0);
                } else {
                    LedDriver::write(stations[i].ledPin, true);
                }
                break;
            case FINISHED:
                LedDriver::write(stations[i].ledPin, (currentMillis / LED_BLINK_FAST_MS) % 2 == 0);
                break;
            case ERROR: {
                unsigned long pos = currentMillis % LED_ERROR_PERIOD_MS;
                if (pos < LED_ERROR_PULSE_MS || (pos >= LED_ERROR_GAP_OFFSET && pos < LED_ERROR_GAP_OFFSET + LED_ERROR_PULSE_MS)) {
                    LedDriver::write(stations[i].ledPin, true);
                } else {
                    LedDriver::write(stations[i].ledPin, false);
                }
                break;
            }
        }
    }
}
