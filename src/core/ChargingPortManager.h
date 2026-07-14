#pragma once

#include "core/Port.h"

const Port* getPorts();

int  selectNextAvailablePort();
void clearSelection();
int  getSelectedPort();

void startCharging(int portIndex, int seconds);
void addTime(int portIndex, int seconds);
void processPayment(int portIndex, int seconds);

void tickPorts();

PortState getPortState(int portIndex);
int       getPortRemainingTime(int portIndex);
int       getPortLedPin(int portIndex);

void initializePorts();
