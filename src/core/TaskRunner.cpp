// ============================================================================
// FILE: TaskRunner.cpp
// 1. PURPOSE:
//    Implements execution methods for tasks and modes, providing fault-isolated
//    launching where a failure in one application does not break subsequent tasks.
// 2. OOPS CONCESPTS DEMONSTRATED:
//    - Unit 1: Static Member Initialization & Definition
//    - Unit 2: Dynamic Binding (task.execute() calls derived implementations)
//    - Unit 4: Exception Handling (try, catch, throw), Stack Unwinding,
//              Exception Translation to TaskExecutionException
// ============================================================================

#include "TaskRunner.h"
#include <windows.h>
#include <iostream>

// ============================================================================
// [OOPS CONCEPT: Unit 1 - Static Member Variable Initialization]
// ============================================================================
int TaskRunner::totalLaunchedTasks = 0;

int TaskRunner::getTotalLaunchedTasks() {
    return totalLaunchedTasks;
}

void TaskRunner::resetStats() {
    totalLaunchedTasks = 0;
}

// ============================================================================
// [OOPS CONCEPT: Unit 4 - Exception Handling: try, catch, and throw]
// Encapsulates polymorphic task execution with custom exception translation.
// ============================================================================
void TaskRunner::runTask(const Task& task) {
    try {
        // [OOPS CONCEPT: Unit 2 - Dynamic Binding / Polymorphic Execution]
        task.execute();
        totalLaunchedTasks++;
    } catch (const std::exception& e) {
        std::cerr << "[TaskRunner Error] Failed to execute task '" 
                  << task.getName() << "': " << e.what() << std::endl;
        // [OOPS CONCEPT: Unit 4 - Throwing Custom Exception]
        throw TaskExecutionException(std::string("Task failed: ") + e.what());
    } catch (...) {
        std::cerr << "[TaskRunner Error] Unknown error executing task: " 
                  << task.getName() << std::endl;
        throw TaskExecutionException("Unknown task execution failure.");
    }
}

// ============================================================================
// [OOPS CONCEPT: Unit 4 - Fault Isolation & Stack Unwinding]
// Catches exceptions per-task so that a failed task never crashes the batch.
// ============================================================================
void TaskRunner::runMode(const Mode& mode) {
    std::cout << "\n>>> [TaskRunner] Initiating batch launch for: " 
              << mode.getName() << " <<<\n";
    
    const auto& tasks = mode.getTasks();
    int successCount = 0;

    for (size_t i = 0; i < tasks.size(); ++i) {
        if (!tasks[i]) continue;
        try {
            runTask(*tasks[i]);
            successCount++;
            Sleep(50); // Brief pause between application launches
        } catch (const TaskExecutionException& e) {
            // [OOPS CONCEPT: Unit 4 - Stack Unwinding: Error caught, remaining tasks proceed]
            std::cerr << "  -> Skipping problematic task [" << i << "]: " 
                      << e.what() << std::endl;
        }
    }

    std::cout << ">>> [TaskRunner] Finished: " << successCount 
              << "/" << tasks.size() << " tasks launched successfully. <<<\n\n";
}
