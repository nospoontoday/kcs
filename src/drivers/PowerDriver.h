#pragma once

class PowerDriver {
public:
    static void begin(int pin);
    static void enable(int pin);
    static void disable(int pin);
};
