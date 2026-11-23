// ============================================================================
// FILE: main.cpp
// 1. PURPOSE:
//    Main application entry point. Coordinates single-instance mutex verification,
//    working directory stabilization, configuration loading, Windows startup
//    synchronization, and launches the DirectX 9 desktop GUI window.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Functions, Modular Programming, Object Instantiation & Lifecycles
//    - Unit 4: Top-Level Exception Handling (try-catch, Exception Hierarchy,
//              Stack Unwinding)
// ============================================================================

#include <iostream>
#include <windows.h>
#include <objbase.h>
#include "core/ConfigLoader.h"
#include "core/TaskRunner.h"
#include "core/Utils.h"
#include "gui/UIViews.h"
#include "gui/AppWindow.h"

// [OOPS CONCEPT: Unit 1 - Functions & Modular Programming]
// [OOPS CONCEPT: Unit 4 - Exception Handling (try-catch, Exception Hierarchy, Stack Unwinding)]
// PRISM Entry Point: Coordinates configuration loading, mode initialization, and GUI loop.

void printBanner() {
    std::cout << "=========================================================\n";
    std::cout << "   ____  ____  _____ ____  __  __ \n";
    std::cout << "  |  _ \\|  _ \\|_   _/ ___||  \\/  |\n";
    std::cout << "  | |_) | |_) | | | \\___ \\| |\\/| |\n";
    std::cout << "  |  __/|  _ <  | |  ___) | |  | |\n";
    std::cout << "  |_|   |_| \\_\\ |_| |____/|_|  |_|\n";
    std::cout << "\n    Quick Task Opener & Mode Manager (Pure C++ Edition)\n";
    std::cout << "    Object-Oriented Programming Systems (OOPS)\n";
    std::cout << "=========================================================\n";
}

int main(int argc, char* argv[]) {
    // Ensure single running instance (prevents duplicate windows if both registry and startup folder trigger on boot)
    HANDLE hMutex = CreateMutexA(NULL, TRUE, "PRISM_TaskOpener_SingleInstance_Mutex");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND existingWnd = FindWindowA("PRISM_WindowClass", NULL);
        if (existingWnd) {
            ShowWindow(existingWnd, SW_RESTORE);
            SetForegroundWindow(existingWnd);
        }
        CloseHandle(hMutex);
        return 0;
    }

    // Ensure working directory is always the executable's directory
    // (Crucial for Windows Startup launch from HKCU Run where working directory is System32)
    char selfPath[MAX_PATH];
    if (GetModuleFileNameA(NULL, selfPath, MAX_PATH) > 0) {
        std::string pathStr(selfPath);
        size_t lastSlash = pathStr.find_last_of("\\/");
        if (lastSlash != std::string::npos) {
            SetCurrentDirectoryA(pathStr.substr(0, lastSlash).c_str());
        }
    }

    // Check if user requested console output
    bool showConsole = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--console" || std::string(argv[i]) == "--debug") {
            showConsole = true;
        }
    }

    // When launched as a desktop app (double-click/shortcut), hide the black console window
    if (!showConsole) {
        HWND consoleWnd = GetConsoleWindow();
        if (consoleWnd != NULL) {
            ShowWindow(consoleWnd, SW_HIDE);
        }
    }

    // Enable UTF-8 encoding in Windows Console
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if (showConsole) {
        printBanner();
    }

    const std::string configFilePath = "config/config.json";

    // Initialize COM subsystem for Windows Shell extensions (browser and folder launching)
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    try {
        if (showConsole) {
            std::cout << "[Init] Loading configuration from: " << configFilePath << "\n";
        }
        ConfigLoader configLoader(configFilePath);

        try {
            configLoader.load();
        } catch (const ConfigFileException& ex) {
            if (showConsole) {
                std::cerr << "[Warning] Could not load config: " << ex.what() << "\n";
                std::cout << "[Init] Initializing default modes and settings...\n";
            }
            // Create default initial configuration
            JsonValue defaultSettings;
            defaultSettings["username"] = "Vedant";
            defaultSettings["startup"] = false;
            defaultSettings["minimize_on_launch"] = false;
            std::vector<Mode> emptyModes;
            configLoader.saveModesAndSettings(emptyModes, defaultSettings);
        }

        std::vector<Mode> loadedModes = configLoader.getModes();
        if (showConsole) {
            std::cout << "[Init] Successfully loaded " << loadedModes.size() 
                      << " mode(s) from config.\n";

            // Display loaded modes using overloaded operator<<
            for (const auto& m : loadedModes) {
                std::cout << "  * " << m << "\n";
            }

            // Demonstrate Static Member Function
            std::cout << "[Stats] Total Mode instances in memory: " 
                      << Mode::getTotalModesCount() << "\n";
        }

        // Initialize UI Coordinator
        UIManager uiManager(configLoader);

        // Auto-sync startup registration with Windows Registry & Startup folder if enabled
        JsonValue settings = configLoader.getSettings();
        if (settings["startup"].asBool(false)) {
            char currentExe[MAX_PATH];
            if (GetModuleFileNameA(NULL, currentExe, MAX_PATH) > 0) {
                Utils::setStartupRegistry(true, currentExe);
            }
        }

        // Create and launch native Win32 DirectX 9 Desktop Window
        AppWindow appWindow(1150, 750, "PRISM - Quick Task Opener (Pure C++ Edition)", uiManager);
        appWindow.run();

    } catch (const std::exception& e) {
        std::cerr << "[Fatal Error] " << e.what() << std::endl;
        CloseHandle(hMutex);
        CoUninitialize();
        return 1;
    }

    CloseHandle(hMutex);
    CoUninitialize();
    return 0;
}
