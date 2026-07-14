#include "output/OutputManager.h"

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
}
