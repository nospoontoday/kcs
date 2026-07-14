#include "core/Port.h"
#include "config/Pins.h"

Port ports[NUM_PORTS] = {
    {LED_PORT_1_PIN, 0, AVAILABLE},
    {LED_PORT_2_PIN, 0, AVAILABLE},
    {LED_PORT_3_PIN, 0, AVAILABLE}
};

int selectedPort = -1;

void initializePorts() {
    for (int i = 0; i < NUM_PORTS; ++i) {
        ports[i].remainingTime = 0;
        ports[i].state = AVAILABLE;
    }
    selectedPort = -1;
}

bool isSelectablePortState(PortState state) {
    return state == AVAILABLE || state == FINISHED || state == CHARGING;
}

int findNextSelectablePort(int startIndex) {
    int nextPort = startIndex;
    for (int i = 0; i < NUM_PORTS; ++i) {
        if (isSelectablePortState(ports[nextPort].state)) {
            return nextPort;
        }
        nextPort = (nextPort + 1) % NUM_PORTS;
    }
    return -1;
}
