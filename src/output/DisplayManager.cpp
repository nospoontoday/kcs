#include "output/DisplayManager.h"
#include "drivers/DisplayDriver.h"

static DisplayDriver driver;

void displayManagerBegin() {
    driver.begin();
}

void displayStartTimer(int totalSeconds) {
    driver.startTimer(totalSeconds);
}

void displayUpdateTimer(int remainingSeconds) {
    driver.updateTimer(remainingSeconds);
}

void displayStopTimer() {
    driver.stopTimer();
}
