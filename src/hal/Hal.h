#pragma once

class Hal {
public:
    enum Mode : int {
        Input        = 0x01,
        Output       = 0x02,
        InputPullup  = 0x05,
    };

    enum Level : int {
        Low  = 0,
        High = 1,
    };

    static void pinMode(int pin, Mode mode);
    static void digitalWrite(int pin, Level value);
    static int  digitalRead(int pin);

    static unsigned long millis();
    static void delay(unsigned long ms);
};
