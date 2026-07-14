#pragma once

#include "core/ChargingStation.h"

const ChargingStation* getStations();

int  selectNextAvailableStation();
void clearSelection();
int  getSelectedStation();

void startCharging(int stationIndex, int seconds);
void addTime(int stationIndex, int seconds);
void processPayment(int stationIndex, int seconds);

void tickStations();

StationState getStationState(int stationIndex);
int          getStationRemainingSeconds(int stationIndex);
int          getStationLedPin(int stationIndex);

void initializeStations();

void updateStations(unsigned long currentMillis);
