// ============================================================================
// FILE: Json.h
// 1. PURPOSE:
//    Declares the JsonValue class representing nodes in a JSON abstract syntax tree (AST),
//    supporting recursive serialization and deserialization without external libraries.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Classes & Objects, Encapsulation, Function Overloading
//    - Unit 3: Operator Overloading (operator[] for map and vector indexing),
//              STL Containers (std::map for key-values, std::vector for arrays)
//    - Unit 4: Custom Exception (JsonParseException : public std::runtime_error)
// ============================================================================

#ifndef JSON_H
#define JSON_H

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <stdexcept>
#include <iostream>

// ============================================================================
// Exception Handling: Custom JSON Parse Exception
// ============================================================================
class JsonParseException : public std::runtime_error {
public:
    explicit JsonParseException(const std::string& msg) 
        : std::runtime_error("JsonParseException: " + msg) {}
};

enum class JsonType {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

// ============================================================================
// Classes & Objects: JsonValue class supporting multiple types
// ============================================================================
class JsonValue {
private:
    JsonType type;
    bool boolVal;
    double numVal;
    std::string strVal;
    std::vector<JsonValue> arrVal;
    std::map<std::string, JsonValue> objVal;

    static void skipWhitespace(const std::string& s, size_t& i);
    static JsonValue parseValue(const std::string& s, size_t& i);
    static JsonValue parseObject(const std::string& s, size_t& i);
    static JsonValue parseArray(const std::string& s, size_t& i);
    static std::string parseStringToken(const std::string& s, size_t& i);
    static JsonValue parseNumberToken(const std::string& s, size_t& i);

public:
    // Constructors
    JsonValue();
    JsonValue(bool b);
    JsonValue(int n);
    JsonValue(double d);
    JsonValue(const char* s);
    JsonValue(const std::string& s);
    JsonValue(const std::vector<JsonValue>& arr);
    JsonValue(const std::map<std::string, JsonValue>& obj);

    // Type queries
    JsonType getType() const { return this->type; } // Usage of "this" pointer
    bool isNull() const { return type == JsonType::Null; }
    bool isBool() const { return type == JsonType::Boolean; }
    bool isNumber() const { return type == JsonType::Number; }
    bool isString() const { return type == JsonType::String; }
    bool isArray() const { return type == JsonType::Array; }
    bool isObject() const { return type == JsonType::Object; }

    // Value extractors
    bool asBool(bool def = false) const;
    double asDouble(double def = 0.0) const;
    int asInt(int def = 0) const;
    std::string asString(const std::string& def = "") const;
    const std::vector<JsonValue>& asArray() const;
    const std::map<std::string, JsonValue>& asObject() const;

    // Mutation helpers
    void push_back(const JsonValue& val);
    bool hasKey(const std::string& key) const;
    void eraseKey(const std::string& key);

    // ========================================================================
    // Operator Overloading
    // ========================================================================
    JsonValue& operator[](const std::string& key);
    const JsonValue& operator[](const std::string& key) const;
    JsonValue& operator[](size_t index);
    const JsonValue& operator[](size_t index) const;

    // Friend function: Stream insertion operator overloading
    friend std::ostream& operator<<(std::ostream& os, const JsonValue& val);

    // Serialization & Parsing
    std::string dump(int indent = 0) const;
    static JsonValue parse(const std::string& jsonStr);

    // ========================================================================
    // Templates: Generic conversion getter
    // ========================================================================
    template<typename T>
    T get() const;
};

// Template specializations
template<>
inline std::string JsonValue::get<std::string>() const {
    return asString();
}

template<>
inline int JsonValue::get<int>() const {
    return asInt();
}

template<>
inline double JsonValue::get<double>() const {
    return asDouble();
}

template<>
inline bool JsonValue::get<bool>() const {
    return asBool();
}

#endif // JSON_H
