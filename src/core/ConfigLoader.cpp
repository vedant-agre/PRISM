// ============================================================================
// FILE: ConfigLoader.cpp
// 1. PURPOSE:
//    Implements file I/O operations using C++ stream classes to read and persist
//    user modes and application settings to disk in JSON format.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Member Functions, "this" Pointer
//    - Unit 4: File Input/Output Streams (std::ifstream, std::ofstream),
//              Stream Buffers (rdbuf), Error State Verification (is_open(), fail()),
//              Throwing Custom Exceptions (ConfigFileException), RAII Stream Cleanup
// ============================================================================

#include "ConfigLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

ConfigLoader::ConfigLoader(const std::string& path) : filePath(path) {}

// ============================================================================
// [OOPS CONCEPT: Unit 4 - File Handling: Reading via std::ifstream]
// Uses stream buffer extraction (rdbuf()) with error status verification.
// ============================================================================
void ConfigLoader::readRawFile(std::string& outContent) const {
    std::ifstream file(this->filePath, std::ios::in);
    if (!file.is_open()) {
        // [OOPS CONCEPT: Unit 4 - Throwing Custom Exception on File Failure]
        throw ConfigFileException("Unable to open configuration file for reading: " + this->filePath);
    }

    std::stringstream buffer;
    buffer << file.rdbuf(); // Fast stream buffer read
    outContent = buffer.str();
    file.close();
}

// ============================================================================
// [OOPS CONCEPT: Unit 4 - File Handling: Writing via std::ofstream]
// Opens with std::ios::trunc for atomic rewrite and checks file.fail().
// ============================================================================
void ConfigLoader::writeRawFile(const std::string& content) const {
    std::ofstream file(this->filePath, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        throw ConfigFileException("Unable to open configuration file for writing: " + this->filePath);
    }

    file << content;
    if (file.fail()) {
        file.close();
        throw ConfigFileException("Write error while saving configuration: " + this->filePath);
    }
    file.close();
}

// ============================================================================
// [OOPS CONCEPT: Unit 4 - Nested Exception Handling & Translation]
// Catches JsonParseException and translates to ConfigFileException.
// ============================================================================
void ConfigLoader::load() {
    std::string content;
    readRawFile(content);
    try {
        this->cachedRoot = JsonValue::parse(content);
    } catch (const JsonParseException& e) {
        throw ConfigFileException(std::string("JSON parse error in config: ") + e.what());
    }
}

std::vector<Mode> ConfigLoader::getModes() const {
    std::vector<Mode> list;
    if (this->cachedRoot.hasKey("modes") && this->cachedRoot["modes"].isArray()) {
        const auto& modesArray = this->cachedRoot["modes"].asArray();
        for (const auto& item : modesArray) {
            list.push_back(Mode::fromJson(item));
        }
    }
    return list;
}

JsonValue ConfigLoader::getSettings() const {
    if (this->cachedRoot.hasKey("settings")) {
        return this->cachedRoot["settings"];
    }
    JsonValue def;
    def["username"] = "Vedant";
    def["startup"] = false;
    def["minimize_on_launch"] = false;
    return def;
}

void ConfigLoader::saveModesAndSettings(const std::vector<Mode>& modes, const JsonValue& settings) {
    JsonValue root;
    root["settings"] = settings;

    JsonValue arr(std::vector<JsonValue>{});
    for (const auto& m : modes) {
        arr.push_back(m.toJson());
    }
    root["modes"] = arr;

    this->cachedRoot = root;
    writeRawFile(root.dump(2));
}

void ConfigLoader::addOrUpdateMode(const Mode& mode) {
    std::vector<Mode> currentModes = getModes();
    bool found = false;
    for (size_t i = 0; i < currentModes.size(); ++i) {
        if (currentModes[i].getId() == mode.getId()) {
            currentModes[i] = mode;
            found = true;
            break;
        }
    }
    if (!found) {
        currentModes.push_back(mode);
    }
    saveModesAndSettings(currentModes, getSettings());
}

bool ConfigLoader::deleteMode(const std::string& modeId) {
    std::vector<Mode> currentModes = getModes();
    size_t before = currentModes.size();
    std::vector<Mode> filtered;
    for (const auto& m : currentModes) {
        if (m.getId() != modeId) {
            filtered.push_back(m);
        }
    }
    if (filtered.size() != before) {
        saveModesAndSettings(filtered, getSettings());
        return true;
    }
    return false;
}

void ConfigLoader::updateSettings(const JsonValue& newSettings) {
    saveModesAndSettings(getModes(), newSettings);
}
