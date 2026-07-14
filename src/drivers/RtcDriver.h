#pragma once

#include <Arduino.h>

class RtcDriver {
public:
    void begin();
    unsigned long getTimestamp() const;
};
