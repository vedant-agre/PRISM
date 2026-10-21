#ifndef TASKRUNNER_H
#define TASKRUNNER_H

#include "Task.h"
#include "Mode.h"
#include <stdexcept>
#include <string>

// ============================================================================
// Exception Handling: Custom Exception for Task Execution Failures
// ============================================================================
class TaskExecutionException : public std::runtime_error {
public:
    explicit TaskExecutionException(const std::string& msg)
        : std::runtime_error("TaskExecutionException: " + msg) {}
};

// ============================================================================
// Classes & Objects: TaskRunner coordinator with static tracking
// ============================================================================
class TaskRunner {
private:
    static int totalLaunchedTasks;

public:
    // Static methods
    static void runTask(const Task& task);
    static void runMode(const Mode& mode);
    static int getTotalLaunchedTasks();
    static void resetStats();
};

#endif // TASKRUNNER_H
