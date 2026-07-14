#pragma once

#include <cstdint>
#include "core/Hourglass.h"

void registerHourglass(uint8_t id);
void unregisterHourglass(uint8_t id);

bool assignToStation(uint8_t hourglassId, int stationId);
void unassignFromStation(uint8_t hourglassId);
void unassignStation(int stationId);

uint8_t         getHourglassForStation(int stationId);
int             getStationForHourglass(uint8_t hourglassId);
const Hourglass* getHourglasses();
const Hourglass* getHourglass(uint8_t id);
int             getRegisteredCount();

void markOnline(uint8_t id);
void markOffline(uint8_t id);
void updateBatteryLevel(uint8_t id, uint8_t level);
void updateLastSeen(uint8_t id);

void updateHourglasses(unsigned long currentMillis);
