#include "core/StateMachine.h"
#include "core/ChargingStationManager.h"
#include "config/FeatureConfig.h"
#include "output/DisplayManager.h"
#include <Arduino.h>

static int displayStation = -1;

void updateStateMachine(EventType event) {
    switch (event) {
        case EventType::BUTTON_CYCLE_PRESSED: {
            int newStation = selectNextAvailableStation();
            if (newStation != -1) {
                Serial.print("Switched to LED ");
                Serial.println(newStation + 1);
            } else {
                Serial.println("No available charging stations.");
            }
            break;
        }

        case EventType::BUTTON_TIMER_PRESSED: {
            int station = getSelectedStation();
            if (station == -1) {
                Serial.println("Invalid");
            } else if (getStationState(station) == WAITING_FOR_PAYMENT) {
                processPayment(station, CHARGE_TIME_PER_COIN_S);
                displayStation = station;
                displayStartTimer(getStationRemainingSeconds(station));
                Serial.print(">>> Payment received! LED ");
                Serial.print(station + 1);
                Serial.print(" charging for ");
                Serial.print(getStationRemainingSeconds(station));
                Serial.println(" seconds.");
            } else if (getStationState(station) == CHARGING) {
                startCharging(station, CHARGE_TIME_PER_COIN_S);
                displayStation = station;
                displayStartTimer(getStationRemainingSeconds(station));
                Serial.print(">>> Added 1 minute! LED ");
                Serial.print(station + 1);
                Serial.print(" total time: ");
                Serial.print(getStationRemainingSeconds(station));
                Serial.println(" seconds.");
            }
            break;
        }

        case EventType::TIMER_TICK: {
            tickStations();
            for (int i = 0; i < NUM_STATIONS; ++i) {
                StationState state = getStationState(i);
                if (state == FINISHED) {
                    Serial.print("*** LED ");
                    Serial.print(i + 1);
                    Serial.println(" TIMER FINISHED! ***");
                    if (i == displayStation) {
                        displayStopTimer();
                        displayStation = -1;
                    }
                } else if (state == CHARGING) {
                    Serial.print("LED ");
                    Serial.print(i + 1);
                    Serial.print(" Time Remaining: ");
                    Serial.print(getStationRemainingSeconds(i));
                    Serial.println("s");
                }
            }
            if (displayStation >= 0 && getStationState(displayStation) == CHARGING) {
                displayUpdateTimer(getStationRemainingSeconds(displayStation));
            }
            break;
        }

        case EventType::SELECTION_TIMEOUT: {
            int station = getSelectedStation();
            clearSelection();

            Serial.print("LED ");
            Serial.print(station + 1);
            Serial.println(" deselected due to inactivity.");
            if (station == displayStation) {
                if (getStationState(displayStation) != CHARGING) {
                    displayStopTimer();
                    displayStation = -1;
                }
            }
            break;
        }

        default:
            break;
    }
}
