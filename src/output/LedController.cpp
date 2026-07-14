#include "output/LedController.h"

void LedController::update(unsigned long currentMillis, const ChargingStation stations[], int numStations, int selectedStation) {
    for (int i = 0; i < numStations; ++i) {
        switch (stations[i].state) {
            case AVAILABLE:
                digitalWrite(stations[i].ledPin, LOW);
                break;
            case SELECTED:
            case WAITING_FOR_PAYMENT:
                digitalWrite(stations[i].ledPin, (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                break;
            case CHARGING:
                if (i == selectedStation) {
                    digitalWrite(stations[i].ledPin, (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                } else {
                    digitalWrite(stations[i].ledPin, HIGH);
                }
                break;
            case FINISHED:
                digitalWrite(stations[i].ledPin, (currentMillis / 100) % 2 == 0 ? HIGH : LOW);
                break;
            case ERROR:
                if ((currentMillis % 1400) < 400 || ((currentMillis % 1400) >= 600 && (currentMillis % 1400) < 1000)) {
                    digitalWrite(stations[i].ledPin, HIGH);
                } else {
                    digitalWrite(stations[i].ledPin, LOW);
                }
                break;
        }
    }
}
