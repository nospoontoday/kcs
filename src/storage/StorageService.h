#pragma once

#include <Arduino.h>
#include <cstdint>

class StorageService {
public:
    void begin();

    bool     putInt(const char* ns, const char* key, int32_t value);
    int32_t  getInt(const char* ns, const char* key, int32_t defaultValue = 0);

    bool     putUInt32(const char* ns, const char* key, uint32_t value);
    uint32_t getUInt32(const char* ns, const char* key, uint32_t defaultValue = 0);

    bool     putBool(const char* ns, const char* key, bool value);
    bool     getBool(const char* ns, const char* key, bool defaultValue = false);

    bool     putString(const char* ns, const char* key, const char* value);
    bool     getString(const char* ns, const char* key,
                        char* buffer, size_t bufferSize,
                        const char* defaultValue = "");

    bool     exists(const char* ns, const char* key);
    bool     remove(const char* ns, const char* key);
    void     clear(const char* ns);
};
