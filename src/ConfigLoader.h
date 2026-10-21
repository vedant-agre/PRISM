#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <string>
#include <vector>
#include <stdexcept>
#include "Mode.h"
#include "Json.h"

// ============================================================================
// Exception Handling: Custom Exception for File and Configuration Errors
// ============================================================================
class ConfigFileException : public std::runtime_error {
public:
    explicit ConfigFileException(const std::string& msg)
        : std::runtime_error("ConfigFileException: " + msg) {}
};

// ============================================================================
// File Handling & Classes: ConfigLoader for file operations on config.json
// ============================================================================
class ConfigLoader {
private:
    std::string filePath;
    JsonValue cachedRoot;

    void readRawFile(std::string& outContent) const;
    void writeRawFile(const std::string& content) const;

public:
    explicit ConfigLoader(const std::string& path);

    // Load operations using std::ifstream
    void load();
    std::vector<Mode> getModes() const;
    JsonValue getSettings() const;

    // Save & Mutation operations using std::ofstream
    void saveModesAndSettings(const std::vector<Mode>& modes, const JsonValue& settings);
    void addOrUpdateMode(const Mode& mode);
    bool deleteMode(const std::string& modeId);
    void updateSettings(const JsonValue& newSettings);

    const std::string& getFilePath() const { return this->filePath; }
};

#endif // CONFIGLOADER_H
