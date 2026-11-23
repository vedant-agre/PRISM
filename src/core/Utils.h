// ============================================================================
// FILE: Utils.h
// 1. PURPOSE:
//    Provides generic algorithms, type conversions, Windows Shell APIs,
//    registry startup management, and desktop shortcut generation.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Functions, Modular Programming, Structs
//    - Unit 3: Function Templates (toString<T>, clampValue<T>, findFirst),
//              Namespace Usage (namespace Utils), Scope Resolution Operator (::)
// ============================================================================

#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <ctime>
#include <fstream>
#include <windows.h>
#include <winreg.h>
#include <winerror.h>

// ============================================================================
// [OOPS CONCEPT: Unit 3 - Namespace Usage and Scope Resolution]
// Encapsulates utility functions and generic templates to avoid global collisions.
// ============================================================================
namespace Utils {

    // ========================================================================
    // [OOPS CONCEPT: Unit 3 - Function Templates]
    // Generic conversions and algorithms working with any type T.
    // ========================================================================
    
    // [Function Template: Converts any printable type T to std::string]
    template<typename T>
    std::string toString(const T& value) {
        std::ostringstream ss;
        ss << value;
        return ss.str();
    }

    // [Function Template: Generic predicate search wrapping STL find_if]
    template<typename Container, typename Predicate>
    auto findFirst(const Container& c, Predicate pred) -> decltype(c.cbegin()) {
        return std::find_if(c.cbegin(), c.cend(), pred);
    }

    // [Function Template: Clamps generic numerical values within a range]
    template<typename T>
    T clampValue(T value, T low, T high) {
        if (value < low) return low;
        if (value > high) return high;
        return value;
    }

    // String utilities
    inline std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }

    // Dynamic greeting based on current local time (clean, professional)
    inline std::string getGreeting(const std::string& = "") {
        time_t now = time(nullptr);
        tm* localTime = localtime(&now);
        int hour = localTime ? localTime->tm_hour : 9;

        if (hour >= 5 && hour < 12) {
            return "Good morning.";
        } else if (hour >= 12 && hour < 17) {
            return "Good afternoon.";
        } else if (hour >= 17 && hour < 22) {
            return "Good evening.";
        } else {
            return "Good night.";
        }
    }

    // Windows Desktop Shortcut Creation Helper
    inline bool createDesktopShortcut(const std::string& targetExe, const std::string& shortcutName) {
        char desktopPath[MAX_PATH];
        if (GetEnvironmentVariableA("USERPROFILE", desktopPath, MAX_PATH) == 0) {
            return false;
        }
        std::string lnkPath = std::string(desktopPath) + "\\Desktop\\" + shortcutName + ".lnk";
        std::string workDir = targetExe;
        size_t lastSlash = workDir.find_last_of("\\/");
        if (lastSlash != std::string::npos) {
            workDir = workDir.substr(0, lastSlash);
        }
        std::string psCmd = "powershell -NoProfile -ExecutionPolicy Bypass -Command \"$ws = New-Object -ComObject WScript.Shell; $s = $ws.CreateShortcut('" + lnkPath + "'); $s.TargetPath = '" + targetExe + "'; $s.WorkingDirectory = '" + workDir + "'; $s.Save()\"";
        int res = system(psCmd.c_str());
        return (res == 0);
    }

    // [OOPS CONCEPT: Unit 3 - Windows Startup Registry & Startup Folder Management]
    inline bool setStartupRegistry(bool enable, const std::string& exePath) {
        // 1. Configure HKCU Run Registry Key
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_SET_VALUE, &hKey) == 0) {
            if (enable) {
                std::string quotedPath = exePath;
                if (quotedPath.empty() || quotedPath.front() != '"') {
                    quotedPath = "\"" + quotedPath + "\"";
                }
                // Register under PRISM_TaskOpener and PRISM to override any old entry
                RegSetValueExA(hKey, "PRISM_TaskOpener", 0, REG_SZ, 
                               reinterpret_cast<const BYTE*>(quotedPath.c_str()), 
                               static_cast<DWORD>(quotedPath.length() + 1));
                RegSetValueExA(hKey, "PRISM", 0, REG_SZ, 
                               reinterpret_cast<const BYTE*>(quotedPath.c_str()), 
                               static_cast<DWORD>(quotedPath.length() + 1));
            } else {
                RegDeleteValueA(hKey, "PRISM_TaskOpener");
                RegDeleteValueA(hKey, "PRISM");
            }
            RegCloseKey(hKey);
        }

        // 2. Configure Windows Startup Folder Shortcut (%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup\PRISM.lnk)
        char appData[MAX_PATH];
        if (GetEnvironmentVariableA("APPDATA", appData, MAX_PATH) > 0) {
            std::string startupLnk = std::string(appData) + "\\Microsoft\\Windows\\Start Menu\\Programs\\Startup\\PRISM.lnk";
            if (enable) {
                std::string workDir = exePath;
                size_t lastSlash = workDir.find_last_of("\\/");
                if (lastSlash != std::string::npos) {
                    workDir = workDir.substr(0, lastSlash);
                }
                std::string psCmd = "powershell -NoProfile -ExecutionPolicy Bypass -Command \"$ws = New-Object -ComObject WScript.Shell; $s = $ws.CreateShortcut('" + startupLnk + "'); $s.TargetPath = '" + exePath + "'; $s.WorkingDirectory = '" + workDir + "'; $s.Save()\"";
                system(psCmd.c_str());
            } else {
                DeleteFileA(startupLnk.c_str());
            }
        }
        return true;
    }

    inline bool isStartupRegistryEnabled() {
        // Check Windows Startup folder shortcut first
        char appData[MAX_PATH];
        if (GetEnvironmentVariableA("APPDATA", appData, MAX_PATH) > 0) {
            std::string startupLnk = std::string(appData) + "\\Microsoft\\Windows\\Start Menu\\Programs\\Startup\\PRISM.lnk";
            DWORD attr = GetFileAttributesA(startupLnk.c_str());
            if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
                return true;
            }
        }

        // Check Windows Registry Run key
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_READ, &hKey) == 0) {
            char valBuf[MAX_PATH * 2];
            DWORD valSize = sizeof(valBuf);
            DWORD valType = 0;
            LONG res = RegQueryValueExA(hKey, "PRISM_TaskOpener", NULL, &valType, reinterpret_cast<LPBYTE>(valBuf), &valSize);
            RegCloseKey(hKey);
            return (res == ERROR_SUCCESS);
        }
        return false;
    }

    inline bool testStartupLaunch() {
        char exePath[MAX_PATH];
        if (GetModuleFileNameA(NULL, exePath, MAX_PATH) > 0) {
            HINSTANCE hInst = ShellExecuteA(NULL, "open", exePath, NULL, NULL, SW_SHOWNORMAL);
            return ((INT_PTR)hInst > 32);
        }
        return false;
    }

    // Application Info structure
    struct AppInfo {
        std::string displayName;
        std::string target; // Executable name or command
    };

    // Scans Registry and common locations for installed applications
    inline std::vector<AppInfo> getInstalledApps() {
        std::vector<AppInfo> apps = {
            { "Visual Studio Code", "code" },
            { "Google Chrome", "chrome.exe" },
            { "Brave Browser", "brave.exe" },
            { "Microsoft Edge", "msedge.exe" },
            { "Notepad", "notepad.exe" },
            { "Calculator", "calc.exe" },
            { "File Explorer", "explorer.exe" },
            { "Windows Terminal", "wt.exe" },
            { "PowerShell", "powershell.exe" },
            { "Command Prompt", "cmd.exe" },
            { "PotPlayer", "PotPlayerMini64.exe" },
            { "Microsoft Word", "WINWORD.EXE" },
            { "Microsoft Excel", "EXCEL.EXE" },
            { "Microsoft PowerPoint", "POWERPNT.EXE" },
            { "Microsoft OneNote", "ONENOTE.EXE" },
            { "Paint", "mspaint.exe" },
            { "Snipping Tool", "SnippingTool.exe" },
            { "Spotify", "spotify.exe" },
            { "Discord", "Discord.exe" },
            { "WinRAR", "WinRAR.exe" }
        };

        HKEY roots[] = { HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };
        for (int r = 0; r < 2; ++r) {
            HKEY hKey;
            if (RegOpenKeyExA(roots[r], "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
                char subkeyName[256];
                DWORD index = 0;
                DWORD nameLen = sizeof(subkeyName);
                while (RegEnumKeyExA(hKey, index++, subkeyName, &nameLen, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
                    std::string exeName = subkeyName;
                    nameLen = sizeof(subkeyName);

                    std::string lowerExe = exeName;
                    for (char& c : lowerExe) c = std::tolower(c);
                    if (lowerExe.find(".dll") != std::string::npos || lowerExe.find("setup") != std::string::npos ||
                        lowerExe.find("install") != std::string::npos || lowerExe.find("helper") != std::string::npos ||
                        lowerExe.find("diag") != std::string::npos) {
                        continue;
                    }

                    bool exists = false;
                    for (const auto& a : apps) {
                        std::string targetLow = a.target;
                        for (char& c : targetLow) c = std::tolower(c);
                        if (targetLow == lowerExe || lowerExe.find(targetLow) != std::string::npos) {
                            exists = true;
                            break;
                        }
                    }

                    if (!exists) {
                        std::string friendly = exeName;
                        size_t dotPos = friendly.find_last_of('.');
                        if (dotPos != std::string::npos) {
                            friendly = friendly.substr(0, dotPos);
                        }
                        if (!friendly.empty()) {
                            friendly[0] = std::toupper(friendly[0]);
                        }
                        apps.push_back({ friendly, exeName });
                    }
                }
                RegCloseKey(hKey);
            }
        }

        return apps;
    }

} // namespace Utils

#endif // UTILS_H
