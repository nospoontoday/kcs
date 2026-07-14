#include "scheduler/TaskScheduler.h"
#include "hal/Hal.h"

TaskScheduler::TaskScheduler() : taskCount(0) {
    for (int i = 0; i < MAX_SCHEDULED_TASKS; ++i) {
        tasks[i].callback   = nullptr;
        tasks[i].intervalMs = 0;
        tasks[i].lastRunMs  = 0;
        tasks[i].enabled    = false;
    }
}

int TaskScheduler::add(std::function<void()> callback, unsigned long intervalMs) {
    if (taskCount >= MAX_SCHEDULED_TASKS) return -1;
    int id = taskCount++;
    tasks[id].callback   = callback;
    tasks[id].intervalMs = intervalMs;
    tasks[id].lastRunMs  = 0;
    tasks[id].enabled    = true;
    return id;
}

void TaskScheduler::remove(int taskId) {
    if (taskId >= 0 && taskId < taskCount) {
        tasks[taskId].enabled = false;
    }
}

void TaskScheduler::setEnabled(int taskId, bool enabled) {
    if (taskId >= 0 && taskId < taskCount) {
        tasks[taskId].enabled = enabled;
    }
}

void TaskScheduler::run() {
    unsigned long now = Hal::millis();
    for (int i = 0; i < taskCount; ++i) {
        if (tasks[i].enabled && (now - tasks[i].lastRunMs >= tasks[i].intervalMs)) {
            tasks[i].lastRunMs = now;
            tasks[i].callback();
        }
    }
}
