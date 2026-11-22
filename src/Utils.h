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

namespace Utils {

    // ========================================================================
    // Templates: Generic algorithms and conversions
    // ========================================================================
    template<typename T>
    std::string toString(const T& value) {
        std::ostringstream ss;
        ss << value;
        return ss.str();
    }

    template<typename Container, typename Predicate>
    auto findFirst(const Container& c, Predicate pred) -> decltype(c.cbegin()) {
        return std::find_if(c.cbegin(), c.cend(), pred);
    }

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

    inline std::string urlDecode(const std::string& in) {
        std::string out;
        out.reserve(in.size());
        for (size_t i = 0; i < in.size(); ++i) {
            if (in[i] == '%' && i + 2 < in.size()) {
                int hexVal = 0;
                std::istringstream hexStream(in.substr(i + 1, 2));
                if (hexStream >> std::hex >> hexVal) {
                    out += static_cast<char>(hexVal);
                    i += 2;
                } else {
                    out += in[i];
                }
            } else if (in[i] == '+') {
                out += ' ';
            } else {
                out += in[i];
            }
        }
        return out;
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

    // Windows Startup Registry Helper
    inline bool setStartupRegistry(bool enable, const std::string& exePath) {
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_SET_VALUE, &hKey) != 0) { // 0 is ERROR_SUCCESS
            return false;
        }
        if (enable) {
            std::string quotedPath = exePath;
            if (quotedPath.empty() || quotedPath.front() != '"') {
                quotedPath = "\"" + quotedPath + "\"";
            }
            RegSetValueExA(hKey, "PRISM_TaskOpener", 0, REG_SZ, 
                           reinterpret_cast<const BYTE*>(quotedPath.c_str()), 
                           static_cast<DWORD>(quotedPath.length() + 1));
        } else {
            RegDeleteValueA(hKey, "PRISM_TaskOpener");
        }
        RegCloseKey(hKey);
        return true;
    }

    inline bool isStartupRegistryEnabled() {
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_READ, &hKey) != 0) {
            return false;
        }
        char valBuf[MAX_PATH * 2];
        DWORD valSize = sizeof(valBuf);
        DWORD valType = 0;
        LONG res = RegQueryValueExA(hKey, "PRISM_TaskOpener", NULL, &valType, reinterpret_cast<LPBYTE>(valBuf), &valSize);
        RegCloseKey(hKey);
        return (res == ERROR_SUCCESS);
    }

    inline bool testStartupLaunch() {
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_READ, &hKey) != 0) {
            return false;
        }
        char valBuf[MAX_PATH * 2];
        DWORD valSize = sizeof(valBuf);
        DWORD valType = 0;
        LONG res = RegQueryValueExA(hKey, "PRISM_TaskOpener", NULL, &valType, reinterpret_cast<LPBYTE>(valBuf), &valSize);
        RegCloseKey(hKey);
        if (res != ERROR_SUCCESS) return false;

        std::string rawCmd = valBuf;
        std::string cleanPath = rawCmd;
        if (cleanPath.size() >= 2 && cleanPath.front() == '"' && cleanPath.back() == '"') {
            cleanPath = cleanPath.substr(1, cleanPath.size() - 2);
        }

        HINSTANCE hInst = ShellExecuteA(NULL, "open", cleanPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
        return ((INT_PTR)hInst > 32);
    }



    // ========================================================================
    // Application Helper: Detect installed and standard Windows software
    // ========================================================================
    struct AppInfo {
        std::string displayName;
        std::string target; // Executable name or command
    };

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

        // Scan Registry App Paths (HKLM and HKCU) for other installed applications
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

                    // Skip internal DLLs or unneeded helpers
                    std::string lowerExe = exeName;
                    for (char& c : lowerExe) c = std::tolower(c);
                    if (lowerExe.find(".dll") != std::string::npos || lowerExe.find("setup") != std::string::npos ||
                        lowerExe.find("install") != std::string::npos || lowerExe.find("helper") != std::string::npos ||
                        lowerExe.find("diag") != std::string::npos) {
                        continue;
                    }

                    // Check if already in apps list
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
