// ============================================================================
// FILE: ConfigLoader.h
// 1. PURPOSE:
//    Declares the file persistence manager ConfigLoader and the custom exception
//    ConfigFileException for reading and writing config.json.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Encapsulation, Const Correctness
//    - Unit 4: File Handling Classes (std::ifstream, std::ofstream),
//              Custom Exception Class (ConfigFileException : public std::runtime_error)
// ============================================================================

#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <string>
#include <vector>
#include <stdexcept>
#include "Mode.h"
#include "Json.h"

// ============================================================================
// [OOPS CONCEPT: Unit 4 - Custom Exception Class: ConfigFileException]
// Inherits from std::runtime_error to report file I/O and JSON parsing errors.
// ============================================================================
class ConfigFileException : public std::runtime_error {
public:
    explicit ConfigFileException(const std::string& msg)
        : std::runtime_error("ConfigFileException: " + msg) {}
};

// ============================================================================
// [OOPS CONCEPT: Unit 4 - File Handling: ConfigLoader]
// Manages reading and writing workspace modes and settings from config.json.
// ============================================================================
class ConfigLoader {
private:
    std::string filePath;
    JsonValue cachedRoot;

    // [OOPS CONCEPT: Unit 4 - Low-level File Streams]
    void readRawFile(std::string& outContent) const;
    void writeRawFile(const std::string& content) const;

public:
    explicit ConfigLoader(const std::string& path);

    // [OOPS CONCEPT: Unit 4 - Stream Reading with std::ifstream]
    void load();
    std::vector<Mode> getModes() const;
    JsonValue getSettings() const;

    // [OOPS CONCEPT: Unit 4 - Stream Writing with std::ofstream]
    void saveModesAndSettings(const std::vector<Mode>& modes, const JsonValue& settings);
    void addOrUpdateMode(const Mode& mode);
    bool deleteMode(const std::string& modeId);
    void updateSettings(const JsonValue& newSettings);

    const std::string& getFilePath() const { return this->filePath; }
};

#endif // CONFIGLOADER_H
