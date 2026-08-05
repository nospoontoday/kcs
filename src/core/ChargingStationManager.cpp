#include "core/ChargingStationManager.h"
#include "config/HardwareConfig.h"
#include "config/FeatureConfig.h"
#include "drivers/PowerDriver.h"
#include "hal/Hal.h"

static ChargingStation stations[NUM_STATIONS] = {
    {0, LED_STATION_1_PIN, RELAY_STATION_1_PIN, 0, AVAILABLE, 0, false},
    {1, LED_STATION_2_PIN, RELAY_STATION_2_PIN, 0, AVAILABLE, 0, false},
    {2, LED_STATION_3_PIN, RELAY_STATION_3_PIN, 0, AVAILABLE, 0, false}
};

static int selectedStation = -1;

const ChargingStation* getStations() {
    return stations;
}

static bool isSelectableStationState(StationState state) {
    return state == AVAILABLE || state == FINISHED || state == CHARGING;
}

static int findNextSelectableStation(int startIndex) {
    int next = startIndex;
    for (int i = 0; i < NUM_STATIONS; ++i) {
        if (isSelectableStationState(stations[next].state)) {
            return next;
        }
        next = (next + 1) % NUM_STATIONS;
    }
    return -1;
}

int selectNextAvailableStation() {
    int startIndex = (selectedStation == -1) ? 0 : (selectedStation + 1) % NUM_STATIONS;
    int next = findNextSelectableStation(startIndex);

    if (next != -1) {
        if (selectedStation != -1 && stations[selectedStation].state == WAITING_FOR_PAYMENT) {
            stations[selectedStation].state = AVAILABLE;
            stations[selectedStation].stateEnteredAt = Hal::millis();
        }

        selectedStation = next;
        if (stations[selectedStation].state == AVAILABLE || stations[selectedStation].state == FINISHED) {
            stations[selectedStation].state = WAITING_FOR_PAYMENT;
            stations[selectedStation].stateEnteredAt = Hal::millis();
        }
    } else {
        selectedStation = -1;
    }

    return selectedStation;
}

void clearSelection() {
    if (selectedStation != -1 && stations[selectedStation].state == WAITING_FOR_PAYMENT) {
        stations[selectedStation].state = AVAILABLE;
        stations[selectedStation].stateEnteredAt = Hal::millis();
    }
    selectedStation = -1;
}

int getSelectedStation() {
    return selectedStation;
}

void startCharging(int stationIndex, int seconds) {
    stations[stationIndex].remainingSeconds += seconds;
    stations[stationIndex].state = CHARGING;
    stations[stationIndex].stateEnteredAt = Hal::millis();
}

void addTime(int stationIndex, int seconds) {
    stations[stationIndex].remainingSeconds += seconds;
}

void processPayment(int stationIndex, int seconds) {
    if (stations[stationIndex].state == WAITING_FOR_PAYMENT) {
        stations[stationIndex].remainingSeconds += seconds;
        stations[stationIndex].state = CHARGING;
        stations[stationIndex].stateEnteredAt = Hal::millis();
    }
}

void tickStations() {
    for (int i = 0; i < NUM_STATIONS; ++i) {
        if (stations[i].state == FINISHED) {
            stations[i].state = AVAILABLE;
            stations[i].stateEnteredAt = Hal::millis();
        }

        if (stations[i].state == CHARGING) {
            if (stations[i].remainingSeconds > 0) {
                stations[i].remainingSeconds--;

                if (stations[i].remainingSeconds == 0) {
                    stations[i].state = FINISHED;
                    stations[i].remainingSeconds = 0;
                    stations[i].stateEnteredAt = Hal::millis();
                }
            }
        }
    }
}

StationState getStationState(int stationIndex) {
    return stations[stationIndex].state;
}

int getStationRemainingSeconds(int stationIndex) {
    return stations[stationIndex].remainingSeconds;
}

int getStationLedPin(int stationIndex) {
    return stations[stationIndex].ledPin;
}

void initializeStations() {
    for (int i = 0; i < NUM_STATIONS; ++i) {
        stations[i].id = i;
        stations[i].remainingSeconds = 0;
        stations[i].state = AVAILABLE;
        stations[i].stateEnteredAt = 0;
        stations[i].powerEnabled = false;
        PowerDriver::begin(stations[i].relayPin);
        PowerDriver::disable(stations[i].relayPin);
    }
    selectedStation = -1;
}

void enablePort(int stationIndex) {
    stations[stationIndex].powerEnabled = true;
    PowerDriver::enable(stations[stationIndex].relayPin);
}

void disablePort(int stationIndex) {
    stations[stationIndex].powerEnabled = false;
    PowerDriver::disable(stations[stationIndex].relayPin);
}

bool isEnabled(int stationIndex) {
    return stations[stationIndex].powerEnabled;
}

void updateStations(unsigned long) {
    // Placeholder — will handle per-loop station logic
    // (MOSFET coordination, state monitoring, etc.)
}
