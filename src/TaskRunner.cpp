#include "TaskRunner.h"
#include <windows.h>
#include <iostream>

// Initialize static member
int TaskRunner::totalLaunchedTasks = 0;

int TaskRunner::getTotalLaunchedTasks() {
    return totalLaunchedTasks;
}

void TaskRunner::resetStats() {
    totalLaunchedTasks = 0;
}

void TaskRunner::runTask(const Task& task) {
    try {
        task.execute();
        totalLaunchedTasks++;
    } catch (const std::exception& e) {
        std::cerr << "[TaskRunner Error] Failed to execute task '" 
                  << task.getName() << "': " << e.what() << std::endl;
        throw TaskExecutionException(std::string("Task failed: ") + e.what());
    } catch (...) {
        std::cerr << "[TaskRunner Error] Unknown error executing task: " 
                  << task.getName() << std::endl;
        throw TaskExecutionException("Unknown task execution failure.");
    }
}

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
            // Small pause between launches for UI stability
            Sleep(250);
        } catch (const TaskExecutionException& e) {
            std::cerr << "  -> Skipping problematic task [" << i << "]: " 
                      << e.what() << std::endl;
        }
    }

    std::cout << ">>> [TaskRunner] Finished: " << successCount 
              << "/" << tasks.size() << " tasks launched successfully. <<<\n\n";
}
