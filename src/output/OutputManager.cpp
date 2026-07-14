#include "output/OutputManager.h"

OutputManager::OutputManager() = default;

void OutputManager::updateOutputs(unsigned long currentMillis) {
    ledController.update(currentMillis);
}
