#pragma once

#include "console/ConsoleTransport.h"

class SerialTransport : public ConsoleTransport {
public:
    void begin() override {}
    int available() override { return Serial.available(); }
    int read() override { return Serial.read(); }
    size_t write(const uint8_t* data, size_t len) override { return Serial.write(data, len); }
};
