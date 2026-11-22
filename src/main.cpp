#include <iostream>
#include <windows.h>
#include <objbase.h>
#include "ConfigLoader.h"
#include "TaskRunner.h"
#include "Utils.h"
#include "gui/UIManager.h"
#include "gui/AppWindow.h"

// ============================================================================
// PRISM - C++ OOPS Quick Task Opener (Pure C++ Desktop GUI Edition)
// Demonstrating 10 Core C++ Concepts:
// 1. Fundamentals of C++
// 2. Decision Making and Loops
// 3. Functions and Modular Programming
// 4. Classes and Objects
// 5. OOP Concepts (Static members, this pointer, Friend functions)
// 6. Operator Overloading (operator[], operator+=, operator<<, operator==)
// 7. Inheritance and Polymorphism (Abstract Task & UIComponent hierarchies)
// 8. Templates and STL (vector, map, findFirst, templates)
// 9. Exception Handling (custom exception classes, try-catch)
// 10. File Handling (std::ifstream, std::ofstream for config.json)
// ============================================================================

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

        // Create and launch native Win32 DirectX 9 Desktop Window
        AppWindow appWindow(1150, 750, "PRISM - Quick Task Opener (Pure C++ Edition)", uiManager);
        appWindow.run();

    } catch (const std::exception& e) {
        std::cerr << "[Fatal Error] " << e.what() << std::endl;
        CoUninitialize();
        return 1;
    }

    CoUninitialize();
    return 0;
}
