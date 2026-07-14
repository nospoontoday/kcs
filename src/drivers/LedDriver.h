#pragma once

class LedDriver {
public:
    static void begin(int pin);
    static void write(int pin, bool on);
};
