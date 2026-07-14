#pragma once

#include <Arduino.h>
#include <functional>
#include "config/FeatureConfig.h"

struct Task {
    std::function<void()> callback;
    unsigned long intervalMs;
    unsigned long lastRunMs;
    bool enabled;
};

class TaskScheduler {
public:
    TaskScheduler();
    int  add(std::function<void()> callback, unsigned long intervalMs);
    void remove(int taskId);
    void setEnabled(int taskId, bool enabled);
    void run();

private:
    Task tasks[MAX_SCHEDULED_TASKS];
    int  taskCount;
};
