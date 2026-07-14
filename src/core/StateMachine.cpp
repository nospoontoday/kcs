#include "core/StateMachine.h"
#include "globals.h"
#include "config/Config.h"
#include <Arduino.h>

void updateStateMachine(EventType event) {
    switch (event) {
        case EventType::BUTTON_CYCLE_PRESSED: {
            int startIndex = (selectedPort == -1) ? 0 : (selectedPort + 1) % NUM_PORTS;
            int nextPort = findNextSelectablePort(startIndex);
            if (nextPort != -1) {
                if (selectedPort != -1 && ports[selectedPort].state == SELECTED) {
                    ports[selectedPort].state = AVAILABLE;
                }

                selectedPort = nextPort;
                if (ports[selectedPort].state == AVAILABLE || ports[selectedPort].state == FINISHED) {
                    ports[selectedPort].state = SELECTED;
                }

                Serial.print("Switched to LED ");
                Serial.println(selectedPort + 1);
            } else {
                selectedPort = -1;
                Serial.println("No available charging ports.");
            }
            break;
        }

        case EventType::BUTTON_TIMER_PRESSED: {
            if (selectedPort == -1) {
                Serial.println("Invalid");
            } else {
                ports[selectedPort].remainingTime += 60;
                ports[selectedPort].state = CHARGING;
                Serial.print(">>> Added 1 minute! LED ");
                Serial.print(selectedPort + 1);
                Serial.print(" total time: ");
                Serial.print(ports[selectedPort].remainingTime);
                Serial.println(" seconds.");
            }
            break;
        }

        case EventType::TIMER_TICK: {
            for (int i = 0; i < NUM_PORTS; ++i) {
                if (ports[i].state == FINISHED) {
                    ports[i].state = AVAILABLE;
                }

                if (ports[i].state == CHARGING) {
                    if (ports[i].remainingTime > 0) {
                        ports[i].remainingTime--;
                        Serial.print("LED ");
                        Serial.print(i + 1);
                        Serial.print(" Time Remaining: ");
                        Serial.print(ports[i].remainingTime);
                        Serial.println("s");

                        if (ports[i].remainingTime == 0) {
                            ports[i].state = FINISHED;
                            ports[i].remainingTime = 0;
                            Serial.print("*** LED ");
                            Serial.print(i + 1);
                            Serial.println(" TIMER FINISHED! ***");
                        }
                    }
                }
            }
            break;
        }

        case EventType::SELECTION_TIMEOUT: {
            if (selectedPort != -1 && ports[selectedPort].state == SELECTED) {
                ports[selectedPort].state = AVAILABLE;
            }

            Serial.print("LED ");
            Serial.print(selectedPort + 1);
            Serial.println(" deselected due to inactivity.");

            selectedPort = -1;
            break;
        }

        default:
            break;
    }
}
