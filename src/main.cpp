#include <Arduino.h>
#include "core/Application.h"

static Application app;

void setup() {
    app.begin();
}

void loop() {
    app.update();
}
