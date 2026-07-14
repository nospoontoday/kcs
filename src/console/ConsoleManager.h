#pragma once

#include <Arduino.h>
#include <functional>
#include "config/HardwareConfig.h"
#include "config/FeatureConfig.h"
#include "console/ConsoleTransport.h"

typedef std::function<void(const char* args)> CommandHandler;

struct ConsoleCommand {
    const char* name;
    const char* description;
    CommandHandler handler;
};

class ConsoleManager {
public:
    void begin(ConsoleTransport* transport);
    void update();

    bool registerCommand(const char* name, const char* description, CommandHandler handler);

    int  getCommandCount() const;
    const ConsoleCommand& getCommand(int index) const;

    void print(const char* text);
    void println(const char* text);
    void println();

private:
    void processLine();
    static void toLower(char* str);

    ConsoleTransport* transport;
    char lineBuffer[CONSOLE_BUFFER_SIZE];
    int  bufferPos;
    ConsoleCommand commands[MAX_CONSOLE_COMMANDS];
    int  commandCount;
};
