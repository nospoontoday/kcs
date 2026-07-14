#include "output/LedController.h"
#include "drivers/LedDriver.h"

void LedController::update(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation) {
    for (int i = 0; i < numStations; ++i) {
        switch (stations[i].state) {
            case AVAILABLE:
                LedDriver::write(stations[i].ledPin, false);
                break;
            case SELECTED:
            case WAITING_FOR_PAYMENT:
                LedDriver::write(stations[i].ledPin, (currentMillis / 500) % 2 == 0);
                break;
            case CHARGING:
                if (i == selectedStation) {
                    LedDriver::write(stations[i].ledPin, (currentMillis / 500) % 2 == 0);
                } else {
                    LedDriver::write(stations[i].ledPin, true);
                }
                break;
            case FINISHED:
                LedDriver::write(stations[i].ledPin, (currentMillis / 100) % 2 == 0);
                break;
            case ERROR:
                if ((currentMillis % 1400) < 400 || ((currentMillis % 1400) >= 600 && (currentMillis % 1400) < 1000)) {
                    LedDriver::write(stations[i].ledPin, true);
                } else {
                    LedDriver::write(stations[i].ledPin, false);
                }
                break;
        }
    }
}
