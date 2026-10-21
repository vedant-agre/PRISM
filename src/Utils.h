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

    // Dynamic greeting based on current local time
    inline std::string getGreeting(const std::string& username) {
        time_t now = time(nullptr);
        tm* localTime = localtime(&now);
        int hour = localTime ? localTime->tm_hour : 9;

        std::string salute;
        if (hour >= 5 && hour < 12) {
            salute = "Good Morning \u2600\uFE0F"; // ☀️
        } else if (hour >= 12 && hour < 17) {
            salute = "Good Afternoon \U0001F324\uFE0F"; // 🌤️
        } else if (hour >= 17 && hour < 22) {
            salute = "Good Evening \U0001F319"; // 🌙
        } else {
            salute = "Good Night \U0001F31F"; // 🌟
        }
        return salute + ", " + username + ".";
    }

    // Windows Desktop Shortcut Creation Helper
    inline bool createDesktopShortcut(const std::string& targetExe, const std::string& shortcutName) {
        char desktopPath[MAX_PATH];
        if (GetEnvironmentVariableA("USERPROFILE", desktopPath, MAX_PATH) == 0) {
            return false;
        }
        std::string lnkPath = std::string(desktopPath) + "\\Desktop\\" + shortcutName + ".url";
        std::ofstream lnk(lnkPath.c_str());
        if (!lnk.is_open()) return false;
        lnk << "[InternetShortcut]\n";
        lnk << "URL=http://localhost:8080\n";
        lnk << "IconIndex=0\n";
        lnk << "IconFile=" << targetExe << "\n";
        lnk.close();
        return true;
    }

    // Windows Startup Registry Helper
    inline bool setStartupRegistry(bool enable, const std::string& exePath) {
        HKEY hKey;
        const char* regSubkey = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
        if (RegOpenKeyExA(HKEY_CURRENT_USER, regSubkey, 0, KEY_SET_VALUE, &hKey) != 0) { // 0 is ERROR_SUCCESS
            return false;
        }
        if (enable) {
            RegSetValueExA(hKey, "PRISM_TaskOpener", 0, REG_SZ, 
                           reinterpret_cast<const BYTE*>(exePath.c_str()), 
                           static_cast<DWORD>(exePath.length() + 1));
        } else {
            RegDeleteValueA(hKey, "PRISM_TaskOpener");
        }
        RegCloseKey(hKey);
        return true;
    }

    // Launch URL as a Standalone Desktop Application Window (No URL bar, no tabs)
    inline void launchAppWindow(const std::string& url) {
        std::vector<std::string> browserCandidates = {
            "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe",
            "C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe",
            "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe",
            "C:\\Program Files (x86)\\Google\\Chrome\\Application\\chrome.exe"
        };

        std::string selectedBrowser = "";
        for (const auto& path : browserCandidates) {
            DWORD attr = GetFileAttributesA(path.c_str());
            if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
                selectedBrowser = path;
                break;
            }
        }

        if (!selectedBrowser.empty()) {
            // App mode flags: opens as a dedicated window without browser chrome
            std::string params = "--app=\"" + url + "\" --window-size=1200,800";
            ShellExecuteA(NULL, "open", selectedBrowser.c_str(), params.c_str(), NULL, SW_SHOWNORMAL);
        } else {
            // Fallback to default browser
            ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
        }
    }

} // namespace Utils

#endif // UTILS_H
