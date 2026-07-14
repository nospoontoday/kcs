#pragma once

#include <Adafruit_ILI9341.h>
#include <SPI.h>

class DisplayDriver {
public:
    DisplayDriver();
    void begin();
    void startTimer(int totalSeconds);
    void updateTimer(int remainingSeconds);
    void stopTimer();

private:
    void drawFrame(Adafruit_ILI9341& tft, bool inverted);
    void fillSand(Adafruit_ILI9341& tft, int fromY, int toY, bool inverted);
    void clearSand(Adafruit_ILI9341& tft, int fromY, int toY, bool inverted);
    void drawStream(Adafruit_ILI9341& tft, int neckY, int dir);
    void initFallingGrains();
    void drawFallingGrains();
    void eraseFallingGrains();

    SPIClass spiBus;
    Adafruit_ILI9341 topLcd;
    Adafruit_ILI9341 bottomLcd;
    int totalSec;
    int prevTopY;
    int prevBotY;
    bool active;
    int tick;
    static const int N_BOT_GRAINS = 6;
    int grainX[N_BOT_GRAINS];
    int grainY[N_BOT_GRAINS];
    bool grainVisible[N_BOT_GRAINS];
    bool grainInit;
};