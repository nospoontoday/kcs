#include "output/OutputManager.h"
#include "config/HardwareConfig.h"
#include "hal/Hal.h"

OutputManager::OutputManager() = default;

void OutputManager::update(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation) {
    ledController.update(currentMillis, stations, numStations, selectedStation);

    for (int i = 0; i < numStations; ++i) {
        if (stations[i].state == CHARGING) {
            enablePort(i);
        } else {
            disablePort(i);
        }
    }

    bool coinEnabled = (selectedStation != -1 &&
        (stations[selectedStation].state == WAITING_FOR_PAYMENT ||
         stations[selectedStation].state == CHARGING));
    Hal::digitalWrite(COIN_ENABLE_PIN, coinEnabled ? Hal::Low : Hal::High);
}
