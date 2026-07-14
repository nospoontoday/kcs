#include "console/ConsoleManager.h"
#include <cstring>

void ConsoleManager::begin(ConsoleTransport* t) {
    transport = t;
    bufferPos = 0;
    commandCount = 0;
    memset(lineBuffer, 0, sizeof(lineBuffer));
    transport->begin();
}

void ConsoleManager::update() {
    if (!transport) return;

    while (transport->available()) {
        int c = transport->read();
        if (c < 0) break;

        if (c == '\n' || c == '\r') {
            if (bufferPos > 0) {
                lineBuffer[bufferPos] = '\0';
                processLine();
                bufferPos = 0;
                memset(lineBuffer, 0, sizeof(lineBuffer));
            }
        } else if (bufferPos < CONSOLE_BUFFER_SIZE - 1) {
            lineBuffer[bufferPos++] = static_cast<char>(c);
        } else {
            println("ERR: line too long");
            bufferPos = 0;
            memset(lineBuffer, 0, sizeof(lineBuffer));
        }
    }
}

bool ConsoleManager::registerCommand(const char* name, const char* description, CommandHandler handler) {
    if (commandCount >= MAX_CONSOLE_COMMANDS) return false;
    commands[commandCount].name = name;
    commands[commandCount].description = description;
    commands[commandCount].handler = handler;
    commandCount++;
    return true;
}

int ConsoleManager::getCommandCount() const {
    return commandCount;
}

const ConsoleCommand& ConsoleManager::getCommand(int index) const {
    return commands[index];
}

void ConsoleManager::print(const char* text) {
    if (transport) {
        transport->write(reinterpret_cast<const uint8_t*>(text), strlen(text));
    }
}

void ConsoleManager::println(const char* text) {
    print(text);
    println();
}

void ConsoleManager::println() {
    if (transport) {
        transport->write(reinterpret_cast<const uint8_t*>("\r\n"), 2);
    }
}

void ConsoleManager::processLine() {
    char name[32];
    const char* args = "";

    strncpy(name, lineBuffer, sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';

    char* space = strchr(name, ' ');
    if (space) {
        *space = '\0';
        args = space + 1;
        while (*args == ' ') args++;
    }

    toLower(name);

    for (int i = 0; i < commandCount; ++i) {
        if (strcmp(commands[i].name, name) == 0) {
            commands[i].handler(args);
            return;
        }
    }

    print("Unknown command: ");
    println(name);
    println("Type 'help' for available commands.");
}

void ConsoleManager::toLower(char* str) {
    while (*str) {
        if (*str >= 'A' && *str <= 'Z') {
            *str += 32;
        }
        str++;
    }
}
