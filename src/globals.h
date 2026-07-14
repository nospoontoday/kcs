#pragma once

#include "core/Port.h"

class Timer;
class ButtonManager;
class OutputManager;

extern Port ports[NUM_PORTS];
extern int selectedPort;
extern Timer timer;
extern ButtonManager buttonManager;
extern OutputManager outputManager;
