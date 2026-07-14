#include "output/OutputManager.h"

OutputManager::OutputManager() = default;

void OutputManager::updateOutputs(unsigned long currentMillis, const Port ports[], int numPorts, int selectedPort) {
    ledController.update(currentMillis, ports, numPorts, selectedPort);
}
