#include "storage/StorageService.h"
#include <Preferences.h>

static Preferences prefs;

void StorageService::begin() {
}

bool StorageService::putInt(const char* ns, const char* key, int32_t value) {
    prefs.begin(ns);
    bool ok = prefs.putInt(key, value);
    prefs.end();
    return ok;
}

int32_t StorageService::getInt(const char* ns, const char* key, int32_t defaultValue) {
    prefs.begin(ns);
    int32_t value = prefs.getInt(key, defaultValue);
    prefs.end();
    return value;
}

bool StorageService::putUInt32(const char* ns, const char* key, uint32_t value) {
    prefs.begin(ns);
    bool ok = prefs.putUInt(key, value);
    prefs.end();
    return ok;
}

uint32_t StorageService::getUInt32(const char* ns, const char* key, uint32_t defaultValue) {
    prefs.begin(ns);
    uint32_t value = prefs.getUInt(key, defaultValue);
    prefs.end();
    return value;
}

bool StorageService::putBool(const char* ns, const char* key, bool value) {
    prefs.begin(ns);
    bool ok = prefs.putBool(key, value);
    prefs.end();
    return ok;
}

bool StorageService::getBool(const char* ns, const char* key, bool defaultValue) {
    prefs.begin(ns);
    bool value = prefs.getBool(key, defaultValue);
    prefs.end();
    return value;
}

bool StorageService::putString(const char* ns, const char* key, const char* value) {
    prefs.begin(ns);
    bool ok = prefs.putString(key, value);
    prefs.end();
    return ok;
}

bool StorageService::getString(const char* ns, const char* key,
                               char* buffer, size_t bufferSize,
                               const char* defaultValue) {
    prefs.begin(ns);
    size_t len = prefs.getString(key, buffer, bufferSize);
    prefs.end();
    if (len == 0) {
        strncpy(buffer, defaultValue, bufferSize);
        buffer[bufferSize - 1] = '\0';
        return false;
    }
    return true;
}

bool StorageService::exists(const char* ns, const char* key) {
    prefs.begin(ns);
    bool found = prefs.isKey(key);
    prefs.end();
    return found;
}

bool StorageService::remove(const char* ns, const char* key) {
    prefs.begin(ns);
    bool ok = prefs.remove(key);
    prefs.end();
    return ok;
}

void StorageService::clear(const char* ns) {
    prefs.begin(ns);
    prefs.clear();
    prefs.end();
}
