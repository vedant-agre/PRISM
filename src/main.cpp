#include <iostream>
#include <windows.h>
#include <shellapi.h>
#include "ConfigLoader.h"
#include "HttpServer.h"
#include "TaskRunner.h"
#include "Utils.h"

// ============================================================================
// PRISM - C++ OOPS Quick Task Opener
// Demonstrating 10 Core C++ Concepts:
// 1. Fundamentals of C++
// 2. Decision Making and Loops
// 3. Functions and Modular Programming
// 4. Classes and Objects
// 5. OOP Concepts (Static members, this pointer, Friend functions)
// 6. Operator Overloading (operator[], operator+=, operator<<, operator==)
// 7. Inheritance and Polymorphism (Abstract Task -> Link, Folder, App, Script)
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
    std::cout << "\n    Quick Task Opener & Mode Manager (C++ Edition)\n";
    std::cout << "    Object-Oriented Programming Systems (OOPS)\n";
    std::cout << "=========================================================\n";
}

int main(int argc, char* argv[]) {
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
    const std::string webDirectory = "web";
    const int serverPort = 8080;

    try {
        std::cout << "[Init] Loading configuration from: " << configFilePath << "\n";
        ConfigLoader configLoader(configFilePath);

        try {
            configLoader.load();
        } catch (const ConfigFileException& ex) {
            std::cerr << "[Warning] Could not load config: " << ex.what() << "\n";
            std::cout << "[Init] Initializing default modes and settings...\n";
            // Create default initial configuration
            JsonValue defaultSettings;
            defaultSettings["username"] = "Vedant";
            defaultSettings["startup"] = false;
            defaultSettings["minimize_on_launch"] = false;
            std::vector<Mode> emptyModes;
            configLoader.saveModesAndSettings(emptyModes, defaultSettings);
        }

        std::vector<Mode> loadedModes = configLoader.getModes();
        std::cout << "[Init] Successfully loaded " << loadedModes.size() 
                  << " mode(s) from config.\n";

        // Display loaded modes using overloaded operator<<
        for (const auto& m : loadedModes) {
            std::cout << "  * " << m << "\n";
        }

        // Demonstrate Static Member Function
        std::cout << "[Stats] Total Mode instances in memory: " 
                  << Mode::getTotalModesCount() << "\n";

        // Initialize and start HTTP server
        HttpServer server(serverPort, configLoader, webDirectory);

        // Automatically launch dedicated desktop application window
        std::string appUrl = "http://localhost:" + std::to_string(serverPort);
        std::cout << "[Launcher] Opening standalone desktop app window at: " << appUrl << "\n";
        Utils::launchAppWindow(appUrl);

        std::cout << "[Server] Press Ctrl+C in this console to terminate PRISM.\n\n";
        server.start();

    } catch (const ServerException& e) {
        std::cerr << "[Fatal Server Error] " << e.what() << std::endl;
        std::cout << "\nTip: If port " << serverPort << " is already in use, please close other apps or restart.\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[Fatal Error] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
