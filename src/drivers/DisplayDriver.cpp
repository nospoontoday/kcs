#include "drivers/DisplayDriver.h"
#include "config/HardwareConfig.h"
#include <Adafruit_GFX.h>

static const uint16_t COL_BG     = 0x0000;
static const uint16_t COL_FRAME  = 0x4228;
static const uint16_t COL_SAND1  = 0xED80;
static const uint16_t COL_SAND2  = 0xD540;
static const uint16_t COL_SAND3  = 0xF7E0;
static const uint16_t COL_STREAM = 0xF6C0;

static const int W = 320;
static const int H = 240;
static const int GRAIN = 4;

static const int CONE_TOP_Y   = 20;
static const int CONE_NECK_Y  = 210;
static const int CONE_CX      = 160;
static const int CONE_TOP_HW  = 130;
static const int CONE_NECK_HW = 8;

// Upper cone: wide at top (CONE_TOP_Y), narrow at bottom (CONE_NECK_Y)
static inline int coneHWTop(int y) {
    if (y <= CONE_TOP_Y) return CONE_TOP_HW;
    if (y >= CONE_NECK_Y) return CONE_NECK_HW;
    float t = (float)(y - CONE_TOP_Y) / (float)(CONE_NECK_Y - CONE_TOP_Y);
    return (int)(CONE_TOP_HW * (1.0f - t) + CONE_NECK_HW * t);
}

// Lower cone: narrow at top (CONE_TOP_Y = tip), wide at bottom (CONE_NECK_Y = base)
static inline int coneHWBot(int y) {
    if (y <= CONE_TOP_Y) return CONE_NECK_HW;
    if (y >= CONE_NECK_Y) return CONE_TOP_HW;
    float t = (float)(y - CONE_TOP_Y) / (float)(CONE_NECK_Y - CONE_TOP_Y);
    return (int)(CONE_NECK_HW * (1.0f - t) + CONE_TOP_HW * t);
}

DisplayDriver::DisplayDriver()
    : spiBus(HSPI),
      topLcd(&spiBus, LCD1_DC_PIN, LCD1_CS_PIN, -1),
      bottomLcd(&spiBus, LCD2_DC_PIN, LCD2_CS_PIN, -1),
      totalSec(0), prevTopY(CONE_TOP_Y), prevBotY(CONE_NECK_Y), active(false), tick(0), grainInit(false) {}

void DisplayDriver::begin() {
    spiBus.begin(LCD_SCK_PIN, -1, LCD_MOSI_PIN, -1);

    topLcd.begin();
    topLcd.setRotation(1);
    topLcd.fillScreen(COL_BG);

    bottomLcd.begin();
    bottomLcd.setRotation(1);
    bottomLcd.fillScreen(COL_BG);
}

void DisplayDriver::startTimer(int totalSeconds) {
    totalSec = totalSeconds;
    active = true;
    tick = 0;

    topLcd.fillScreen(COL_BG);
    bottomLcd.fillScreen(COL_BG);

    drawFrame(topLcd, false);
    drawFrame(bottomLcd, true);

    prevTopY = CONE_TOP_Y;
    fillSand(topLcd, CONE_TOP_Y, CONE_NECK_Y, false);

    prevBotY = CONE_NECK_Y;
    initFallingGrains();
}

void DisplayDriver::updateTimer(int remainingSeconds) {
    if (!active || totalSec == 0) return;
    tick++;

    float fraction = (float)remainingSeconds / (float)totalSec;
    int coneH = CONE_NECK_Y - CONE_TOP_Y;

    // Upper cone: sand depletes from top. fill_top_y moves down as time passes.
    int newTopY = CONE_TOP_Y + (int)(coneH * (1.0f - fraction));
    if (newTopY > CONE_NECK_Y) newTopY = CONE_NECK_Y;
    if (newTopY < CONE_TOP_Y) newTopY = CONE_TOP_Y;

    // Lower cone: pile grows upward from the base. The pile surface (top of
    // accumulated sand) starts at CONE_NECK_Y (empty) and rises toward
    // CONE_TOP_Y as sand accumulates.
    int newBotY = CONE_NECK_Y - (int)(coneH * (1.0f - fraction));
    if (newBotY > CONE_NECK_Y) newBotY = CONE_NECK_Y;
    if (newBotY < CONE_TOP_Y) newBotY = CONE_TOP_Y;

    // Upper cone: clear newly emptied rows
    if (newTopY > prevTopY) {
        clearSand(topLcd, prevTopY, newTopY, false);
        prevTopY = newTopY;
    }

    // Lower cone: fill newly risen rows (from the old surface down to the new
    // surface). Since the surface rises, newBotY < prevBotY.
    if (newBotY < prevBotY) {
        fillSand(bottomLcd, newBotY, prevBotY, true);
        prevBotY = newBotY;
    }

    drawFrame(topLcd, false);
    drawFrame(bottomLcd, true);

    drawStream(topLcd, CONE_NECK_Y, 1);
    drawFallingGrains();

    if (remainingSeconds <= 0) {
        active = false;
        topLcd.fillRect(CONE_CX - 2, CONE_NECK_Y - 16, 5, 16, COL_BG);
        eraseFallingGrains();
    }
}

void DisplayDriver::stopTimer() {
    active = false;
    grainInit = false;
    topLcd.fillScreen(COL_BG);
    bottomLcd.fillScreen(COL_BG);
}

void DisplayDriver::drawFrame(Adafruit_ILI9341& tft, bool inverted) {
    int topHW = inverted ? CONE_NECK_HW : CONE_TOP_HW;
    tft.drawFastHLine(CONE_CX - topHW, CONE_TOP_Y, topHW * 2 + 1, COL_FRAME);
    tft.drawFastHLine(CONE_CX - topHW, CONE_TOP_Y + 1, topHW * 2 + 1, COL_FRAME);
    for (int y = CONE_TOP_Y; y <= CONE_NECK_Y; y++) {
        int hw = inverted ? coneHWBot(y) : coneHWTop(y);
        tft.drawPixel(CONE_CX - hw - 1, y, COL_FRAME);
        tft.drawPixel(CONE_CX - hw, y, COL_FRAME);
        tft.drawPixel(CONE_CX + hw, y, COL_FRAME);
        tft.drawPixel(CONE_CX + hw + 1, y, COL_FRAME);
    }
}

void DisplayDriver::fillSand(Adafruit_ILI9341& tft, int fromY, int toY, bool inverted) {
    for (int y = fromY; y < toY; y++) {
        int hw = inverted ? coneHWBot(y) : coneHWTop(y);
        int x0 = CONE_CX - hw + 3;
        int x1 = CONE_CX + hw - 2;
        if (x1 <= x0) continue;
        for (int x = x0; x <= x1; x += GRAIN) {
            uint16_t col;
            int idx = (x / GRAIN + y / GRAIN);
            if (idx % 5 == 0) col = COL_SAND2;
            else if (idx % 7 == 0) col = COL_SAND3;
            else col = COL_SAND1;
            int gw = GRAIN;
            if (x + gw > x1 + 1) gw = x1 + 1 - x;
            tft.fillRect(x, y, gw, 1, col);
        }
    }
}

void DisplayDriver::clearSand(Adafruit_ILI9341& tft, int fromY, int toY, bool inverted) {
    for (int y = fromY; y < toY; y++) {
        int hw = inverted ? coneHWBot(y) : coneHWTop(y);
        int x0 = CONE_CX - hw + 3;
        int x1 = CONE_CX + hw - 2;
        if (x1 <= x0) continue;
        tft.fillRect(x0, y, x1 - x0 + 1, 1, COL_BG);
    }
}

void DisplayDriver::drawStream(Adafruit_ILI9341& tft, int neckY, int dir) {
    int streamH = 16;
    int sx = CONE_CX - 1;
    int sy;

    if (dir > 0) {
        sy = neckY - streamH;
    } else {
        sy = neckY;
    }

    tft.fillRect(sx, sy, 3, streamH, COL_BG);

    if (!active) return;

    for (int i = 0; i < streamH; i += 3) {
        int py = (i + tick * dir) % streamH;
        if (py < 0) py += streamH;
        int ry = sy + py;
        if (ry >= CONE_TOP_Y && ry < CONE_NECK_Y) {
            tft.fillRect(sx, ry, 3, 2, COL_STREAM);
        }
    }
}

void DisplayDriver::initFallingGrains() {
    // Scatter grains across the fall window (tip -> current pile surface).
    for (int i = 0; i < N_BOT_GRAINS; i++) {
        grainY[i] = CONE_TOP_Y + 2 + ((i * 30) % 180);
        if (grainY[i] > CONE_NECK_Y - 2) grainY[i] = CONE_NECK_Y - 2;
        int hw = coneHWBot(grainY[i]) - 3;
        if (hw < 0) hw = 0;
        grainX[i] = CONE_CX + (((i * 7) % (hw * 2 + 1)) - hw);
        grainVisible[i] = false;
    }
    grainInit = true;
}

void DisplayDriver::drawFallingGrains() {
    if (!grainInit) return;

    if (active) {
        for (int i = 0; i < N_BOT_GRAINS; i++) {
            // Erase previous position.
            if (grainVisible[i]) {
                bottomLcd.fillRect(grainX[i], grainY[i], 2, 2, COL_BG);
                grainVisible[i] = false;
            }
            int surface = prevBotY;
            // Advance / wrap.
            grainY[i] += 4;
            if (grainY[i] + 2 >= surface) {
                grainY[i] = CONE_TOP_Y + 2 + ((tick + i * 13) % 16);
                int hw = coneHWBot(grainY[i]) - 3;
                if (hw < 0) hw = 0;
                grainX[i] = CONE_CX + (((tick + i * 5) % (hw * 2 + 1)) - hw);
            } else {
                // Keep x within current cone width.
                int hw = coneHWBot(grainY[i]) - 3;
                if (hw < 0) hw = 0;
                if (grainX[i] < CONE_CX - hw) grainX[i] = CONE_CX - hw;
                if (grainX[i] > CONE_CX + hw) grainX[i] = CONE_CX + hw;
            }
            // Draw if above the surface.
            if (grainY[i] + 2 < surface && grainY[i] < CONE_NECK_Y) {
                bottomLcd.fillRect(grainX[i], grainY[i], 2, 2, COL_STREAM);
                grainVisible[i] = true;
            }
        }
    }
}

void DisplayDriver::eraseFallingGrains() {
    for (int i = 0; i < N_BOT_GRAINS; i++) {
        if (grainVisible[i]) {
            bottomLcd.fillRect(grainX[i], grainY[i], 2, 2, COL_BG);
            grainVisible[i] = false;
        }
    }
    grainInit = false;
}