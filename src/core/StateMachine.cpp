#include "core/StateMachine.h"
#include "core/ChargingPortManager.h"
#include "config/Config.h"
#include <Arduino.h>

void updateStateMachine(EventType event) {
    switch (event) {
        case EventType::BUTTON_CYCLE_PRESSED: {
            int newPort = selectNextAvailablePort();
            if (newPort != -1) {
                Serial.print("Switched to LED ");
                Serial.println(newPort + 1);
            } else {
                Serial.println("No available charging ports.");
            }
            break;
        }

        case EventType::BUTTON_TIMER_PRESSED: {
            int port = getSelectedPort();
            if (port == -1) {
                Serial.println("Invalid");
            } else if (getPortState(port) == WAITING_FOR_PAYMENT) {
                processPayment(port, 60);
                Serial.print(">>> Payment received! LED ");
                Serial.print(port + 1);
                Serial.print(" charging for ");
                Serial.print(getPortRemainingTime(port));
                Serial.println(" seconds.");
            } else if (getPortState(port) == CHARGING) {
                startCharging(port, 60);
                Serial.print(">>> Added 1 minute! LED ");
                Serial.print(port + 1);
                Serial.print(" total time: ");
                Serial.print(getPortRemainingTime(port));
                Serial.println(" seconds.");
            }
            break;
        }

        case EventType::TIMER_TICK: {
            tickPorts();
            for (int i = 0; i < NUM_PORTS; ++i) {
                PortState state = getPortState(i);
                if (state == FINISHED) {
                    Serial.print("*** LED ");
                    Serial.print(i + 1);
                    Serial.println(" TIMER FINISHED! ***");
                } else if (state == CHARGING) {
                    Serial.print("LED ");
                    Serial.print(i + 1);
                    Serial.print(" Time Remaining: ");
                    Serial.print(getPortRemainingTime(i));
                    Serial.println("s");
                }
            }
            break;
        }

        case EventType::SELECTION_TIMEOUT: {
            int port = getSelectedPort();
            clearSelection();

            Serial.print("LED ");
            Serial.print(port + 1);
            Serial.println(" deselected due to inactivity.");
            break;
        }

        default:
            break;
    }
}
