#include "output/LedController.h"

void LedController::update(unsigned long currentMillis, const Port ports[], int numPorts, int selectedPort) {
    for (int i = 0; i < numPorts; ++i) {
        switch (ports[i].state) {
            case AVAILABLE:
                digitalWrite(ports[i].ledPin, LOW);
                break;
            case SELECTED:
            case WAITING_FOR_PAYMENT:
                digitalWrite(ports[i].ledPin, (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                break;
            case CHARGING:
                if (i == selectedPort) {
                    digitalWrite(ports[i].ledPin, (currentMillis / 500) % 2 == 0 ? HIGH : LOW);
                } else {
                    digitalWrite(ports[i].ledPin, HIGH);
                }
                break;
            case FINISHED:
                digitalWrite(ports[i].ledPin, (currentMillis / 100) % 2 == 0 ? HIGH : LOW);
                break;
            case ERROR:
                if ((currentMillis % 1400) < 400 || ((currentMillis % 1400) >= 600 && (currentMillis % 1400) < 1000)) {
                    digitalWrite(ports[i].ledPin, HIGH);
                } else {
                    digitalWrite(ports[i].ledPin, LOW);
                }
                break;
        }
    }
}
