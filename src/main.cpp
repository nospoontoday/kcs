#include <Arduino.h>
#include <WiFi.h>
#include "core/Application.h"

static Application app;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    app.begin();
    Serial.begin(9600); WiFi.mode(WIFI_STA); Serial.println(WiFi.macAddress());
}

void loop() {
    app.update();
}
