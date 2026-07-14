#include "core/ChargingPortManager.h"
#include "config/Config.h"
#include "config/Pins.h"
#include <Arduino.h>

static Port ports[NUM_PORTS] = {
    {LED_PORT_1_PIN, 0, AVAILABLE, 0},
    {LED_PORT_2_PIN, 0, AVAILABLE, 0},
    {LED_PORT_3_PIN, 0, AVAILABLE, 0}
};

static int selectedPort = -1;

const Port* getPorts() {
    return ports;
}

static bool isSelectablePortState(PortState state) {
    return state == AVAILABLE || state == FINISHED || state == CHARGING;
}

static int findNextSelectablePort(int startIndex) {
    int nextPort = startIndex;
    for (int i = 0; i < NUM_PORTS; ++i) {
        if (isSelectablePortState(ports[nextPort].state)) {
            return nextPort;
        }
        nextPort = (nextPort + 1) % NUM_PORTS;
    }
    return -1;
}

int selectNextAvailablePort() {
    int startIndex = (selectedPort == -1) ? 0 : (selectedPort + 1) % NUM_PORTS;
    int nextPort = findNextSelectablePort(startIndex);

    if (nextPort != -1) {
        if (selectedPort != -1 && ports[selectedPort].state == WAITING_FOR_PAYMENT) {
            ports[selectedPort].state = AVAILABLE;
            ports[selectedPort].stateEnteredAt = millis();
        }

        selectedPort = nextPort;
        if (ports[selectedPort].state == AVAILABLE || ports[selectedPort].state == FINISHED) {
            ports[selectedPort].state = WAITING_FOR_PAYMENT;
            ports[selectedPort].stateEnteredAt = millis();
        }
    } else {
        selectedPort = -1;
    }

    return selectedPort;
}

void clearSelection() {
    if (selectedPort != -1 && ports[selectedPort].state == WAITING_FOR_PAYMENT) {
        ports[selectedPort].state = AVAILABLE;
        ports[selectedPort].stateEnteredAt = millis();
    }
    selectedPort = -1;
}

int getSelectedPort() {
    return selectedPort;
}

void startCharging(int portIndex, int seconds) {
    ports[portIndex].remainingTime += seconds;
    ports[portIndex].state = CHARGING;
    ports[portIndex].stateEnteredAt = millis();
}

void addTime(int portIndex, int seconds) {
    ports[portIndex].remainingTime += seconds;
}

void processPayment(int portIndex, int seconds) {
    if (ports[portIndex].state == WAITING_FOR_PAYMENT) {
        ports[portIndex].remainingTime += seconds;
        ports[portIndex].state = CHARGING;
        ports[portIndex].stateEnteredAt = millis();
    }
}

void tickPorts() {
    for (int i = 0; i < NUM_PORTS; ++i) {
        if (ports[i].state == FINISHED) {
            ports[i].state = AVAILABLE;
            ports[i].stateEnteredAt = millis();
        }

        if (ports[i].state == CHARGING) {
            if (ports[i].remainingTime > 0) {
                ports[i].remainingTime--;

                if (ports[i].remainingTime == 0) {
                    ports[i].state = FINISHED;
                    ports[i].remainingTime = 0;
                    ports[i].stateEnteredAt = millis();
                }
            }
        }
    }
}

PortState getPortState(int portIndex) {
    return ports[portIndex].state;
}

int getPortRemainingTime(int portIndex) {
    return ports[portIndex].remainingTime;
}

int getPortLedPin(int portIndex) {
    return ports[portIndex].ledPin;
}

void initializePorts() {
    for (int i = 0; i < NUM_PORTS; ++i) {
        ports[i].remainingTime = 0;
        ports[i].state = AVAILABLE;
        ports[i].stateEnteredAt = 0;
    }
    selectedPort = -1;
}
