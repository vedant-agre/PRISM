// ============================================================================
// FILE: TaskRunner.h
// 1. PURPOSE:
//    Declares the batch execution coordinator and the custom exception class
//    TaskExecutionException for resilient workspace launching.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Static Member Variable & Static Member Functions
//    - Unit 2: Polymorphic parameter passing (const Task&, const Mode&)
//    - Unit 4: Custom Exception Hierarchy (TaskExecutionException : public std::runtime_error)
// ============================================================================

#ifndef TASKRUNNER_H
#define TASKRUNNER_H

#include "Task.h"
#include "Mode.h"
#include <stdexcept>
#include <string>

// ============================================================================
// [OOPS CONCEPT: Unit 4 - Custom Exception Class]
// Inherits from std::runtime_error to provide specialized task failure reporting.
// ============================================================================
class TaskExecutionException : public std::runtime_error {
public:
    explicit TaskExecutionException(const std::string& msg)
        : std::runtime_error("TaskExecutionException: " + msg) {}
};

// ============================================================================
// [OOPS CONCEPT: Unit 1 - Classes & Objects: TaskRunner]
// Static coordinator managing batch task execution and exception safety.
// ============================================================================
class TaskRunner {
private:
    // [OOPS CONCEPT: Unit 1 - Static Member Variable]
    // Tracks total tasks launched during the session.
    static int totalLaunchedTasks;

public:
    // [OOPS CONCEPT: Unit 1 - Static Member Functions]
    static void runTask(const Task& task);
    static void runMode(const Mode& mode);
    static int getTotalLaunchedTasks();
    static void resetStats();
};

#endif // TASKRUNNER_H
