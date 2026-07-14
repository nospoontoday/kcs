#pragma once

#include <Arduino.h>
#include <cstddef>
#include <cstdint>

class ConsoleTransport {
public:
    virtual ~ConsoleTransport() = default;
    virtual void begin() = 0;
    virtual int available() = 0;
    virtual int read() = 0;
    virtual size_t write(const uint8_t* data, size_t len) = 0;
};
