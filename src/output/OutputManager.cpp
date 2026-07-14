#include "output/OutputManager.h"

OutputManager::OutputManager() = default;

void OutputManager::updateOutputs(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation) {
    ledController.update(currentMillis, stations, numStations, selectedStation);
}
