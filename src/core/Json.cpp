// ============================================================================
// FILE: Json.cpp
// 1. PURPOSE:
//    Implements recursive parsing and string serialization for JSON data structures,
//    managing token scanning, string escaping, and error reporting.
// 2. OOPS CONCEPTS DEMONSTRATED:
//    - Unit 1: Overloaded Constructors, Encapsulation, Member Functions
//    - Unit 3: Operator Overloading (operator[]), STL std::map and std::vector
//    - Unit 4: Throwing Custom Exceptions (JsonParseException)
// ============================================================================

#include "Json.h"
#include <cctype>
#include <iomanip>

// Default constructor
JsonValue::JsonValue() : type(JsonType::Null), boolVal(false), numVal(0.0) {}
JsonValue::JsonValue(bool b) : type(JsonType::Boolean), boolVal(b), numVal(0.0) {}
JsonValue::JsonValue(int n) : type(JsonType::Number), boolVal(false), numVal(static_cast<double>(n)) {}
JsonValue::JsonValue(double d) : type(JsonType::Number), boolVal(false), numVal(d) {}
JsonValue::JsonValue(const char* s) : type(JsonType::String), boolVal(false), numVal(0.0), strVal(s ? s : "") {}
JsonValue::JsonValue(const std::string& s) : type(JsonType::String), boolVal(false), numVal(0.0), strVal(s) {}
JsonValue::JsonValue(const std::vector<JsonValue>& arr) : type(JsonType::Array), boolVal(false), numVal(0.0), arrVal(arr) {}
JsonValue::JsonValue(const std::map<std::string, JsonValue>& obj) : type(JsonType::Object), boolVal(false), numVal(0.0), objVal(obj) {}

bool JsonValue::asBool(bool def) const {
    if (this->type == JsonType::Boolean) return this->boolVal;
    return def;
}

double JsonValue::asDouble(double def) const {
    if (this->type == JsonType::Number) return this->numVal;
    return def;
}

int JsonValue::asInt(int def) const {
    if (this->type == JsonType::Number) return static_cast<int>(this->numVal);
    return def;
}

std::string JsonValue::asString(const std::string& def) const {
    if (this->type == JsonType::String) return this->strVal;
    return def;
}

const std::vector<JsonValue>& JsonValue::asArray() const {
    return this->arrVal;
}

const std::map<std::string, JsonValue>& JsonValue::asObject() const {
    return this->objVal;
}

void JsonValue::push_back(const JsonValue& val) {
    if (this->type != JsonType::Array) {
        this->type = JsonType::Array;
        this->arrVal.clear();
    }
    this->arrVal.push_back(val);
}

bool JsonValue::hasKey(const std::string& key) const {
    if (this->type != JsonType::Object) return false;
    return this->objVal.find(key) != this->objVal.end();
}

void JsonValue::eraseKey(const std::string& key) {
    if (this->type == JsonType::Object) {
        this->objVal.erase(key);
    }
}

// Operator Overloading for std::string key lookup
JsonValue& JsonValue::operator[](const std::string& key) {
    if (this->type != JsonType::Object) {
        this->type = JsonType::Object;
        this->objVal.clear();
    }
    return this->objVal[key];
}

const JsonValue& JsonValue::operator[](const std::string& key) const {
    static const JsonValue nullVal;
    if (this->type != JsonType::Object) return nullVal;
    auto it = this->objVal.find(key);
    if (it != this->objVal.end()) {
        return it->second;
    }
    return nullVal;
}

// Operator Overloading for index lookup
JsonValue& JsonValue::operator[](size_t index) {
    if (this->type != JsonType::Array) {
        this->type = JsonType::Array;
        this->arrVal.clear();
    }
    if (index >= this->arrVal.size()) {
        this->arrVal.resize(index + 1);
    }
    return this->arrVal[index];
}

const JsonValue& JsonValue::operator[](size_t index) const {
    static const JsonValue nullVal;
    if (this->type != JsonType::Array || index >= this->arrVal.size()) {
        return nullVal;
    }
    return this->arrVal[index];
}

// Friend function operator<<
std::ostream& operator<<(std::ostream& os, const JsonValue& val) {
    os << val.dump();
    return os;
}

// Helper: escape string
static std::string escapeString(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b";  break;
            case '\f': out += "\\f";  break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (static_cast<unsigned char>(c) < 32) {
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out += c;
                }
                break;
        }
    }
    out += "\"";
    return out;
}

std::string JsonValue::dump(int indent) const {
    std::ostringstream ss;
    std::string indStr(indent * 2, ' ');
    std::string childInd((indent + 1) * 2, ' ');

    switch (this->type) {
        case JsonType::Null:
            return "null";
        case JsonType::Boolean:
            return this->boolVal ? "true" : "false";
        case JsonType::Number: {
            if (this->numVal == static_cast<int>(this->numVal)) {
                return std::to_string(static_cast<int>(this->numVal));
            } else {
                std::ostringstream numSs;
                numSs << this->numVal;
                return numSs.str();
            }
        }
        case JsonType::String:
            return escapeString(this->strVal);
        case JsonType::Array: {
            if (this->arrVal.empty()) return "[]";
            ss << "[\n";
            for (size_t i = 0; i < this->arrVal.size(); ++i) {
                ss << childInd << this->arrVal[i].dump(indent + 1);
                if (i + 1 < this->arrVal.size()) ss << ",";
                ss << "\n";
            }
            ss << indStr << "]";
            return ss.str();
        }
        case JsonType::Object: {
            if (this->objVal.empty()) return "{}";
            ss << "{\n";
            size_t count = 0;
            for (const auto& kv : this->objVal) {
                ss << childInd << escapeString(kv.first) << ": " << kv.second.dump(indent + 1);
                if (++count < this->objVal.size()) ss << ",";
                ss << "\n";
            }
            ss << indStr << "}";
            return ss.str();
        }
    }
    return "null";
}

void JsonValue::skipWhitespace(const std::string& s, size_t& i) {
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) {
        ++i;
    }
}

std::string JsonValue::parseStringToken(const std::string& s, size_t& i) {
    if (i >= s.size() || s[i] != '"') {
        throw JsonParseException("Expected '\"' at position " + std::to_string(i));
    }
    ++i;
    std::string res;
    while (i < s.size()) {
        char c = s[i++];
        if (c == '"') {
            return res;
        } else if (c == '\\') {
            if (i >= s.size()) throw JsonParseException("Unexpected end of string escape");
            char esc = s[i++];
            switch (esc) {
                case '"':  res += '"';  break;
                case '\\': res += '\\'; break;
                case '/':  res += '/';  break;
                case 'b':  res += '\b'; break;
                case 'f':  res += '\f'; break;
                case 'n':  res += '\n'; break;
                case 'r':  res += '\r'; break;
                case 't':  res += '\t'; break;
                case 'u': {
                    // skip 4 hex digits for simplicity or parse
                    if (i + 4 <= s.size()) i += 4;
                    res += '?';
                    break;
                }
                default: res += esc; break;
            }
        } else {
            res += c;
        }
    }
    throw JsonParseException("Unterminated string");
}

JsonValue JsonValue::parseNumberToken(const std::string& s, size_t& i) {
    size_t start = i;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) ++i;
    while (i < s.size() && (std::isdigit(s[i]) || s[i] == '.' || s[i] == 'e' || s[i] == 'E' || s[i] == '+' || s[i] == '-')) {
        ++i;
    }
    std::string numPart = s.substr(start, i - start);
    try {
        double val = std::stod(numPart);
        return JsonValue(val);
    } catch (...) {
        throw JsonParseException("Invalid number format: " + numPart);
    }
}

JsonValue JsonValue::parseArray(const std::string& s, size_t& i) {
    ++i; // skip '['
    std::vector<JsonValue> list;
    skipWhitespace(s, i);
    if (i < s.size() && s[i] == ']') {
        ++i;
        return JsonValue(list);
    }
    while (i < s.size()) {
        skipWhitespace(s, i);
        list.push_back(parseValue(s, i));
        skipWhitespace(s, i);
        if (i < s.size() && s[i] == ',') {
            ++i;
        } else if (i < s.size() && s[i] == ']') {
            ++i;
            break;
        } else {
            throw JsonParseException("Expected ',' or ']' in array at position " + std::to_string(i));
        }
    }
    return JsonValue(list);
}

JsonValue JsonValue::parseObject(const std::string& s, size_t& i) {
    ++i; // skip '{'
    std::map<std::string, JsonValue> obj;
    skipWhitespace(s, i);
    if (i < s.size() && s[i] == '}') {
        ++i;
        return JsonValue(obj);
    }
    while (i < s.size()) {
        skipWhitespace(s, i);
        if (i >= s.size() || s[i] != '"') {
            throw JsonParseException("Expected string key in object at position " + std::to_string(i));
        }
        std::string key = parseStringToken(s, i);
        skipWhitespace(s, i);
        if (i >= s.size() || s[i] != ':') {
            throw JsonParseException("Expected ':' after key at position " + std::to_string(i));
        }
        ++i; // skip ':'
        skipWhitespace(s, i);
        JsonValue val = parseValue(s, i);
        obj[key] = val;
        skipWhitespace(s, i);
        if (i < s.size() && s[i] == ',') {
            ++i;
        } else if (i < s.size() && s[i] == '}') {
            ++i;
            break;
        } else {
            throw JsonParseException("Expected ',' or '}' in object at position " + std::to_string(i));
        }
    }
    return JsonValue(obj);
}

JsonValue JsonValue::parseValue(const std::string& s, size_t& i) {
    skipWhitespace(s, i);
    if (i >= s.size()) throw JsonParseException("Unexpected end of input");

    char c = s[i];
    if (c == '{') {
        return parseObject(s, i);
    } else if (c == '[') {
        return parseArray(s, i);
    } else if (c == '"') {
        return JsonValue(parseStringToken(s, i));
    } else if (c == 't' && s.compare(i, 4, "true") == 0) {
        i += 4;
        return JsonValue(true);
    } else if (c == 'f' && s.compare(i, 5, "false") == 0) {
        i += 5;
        return JsonValue(false);
    } else if (c == 'n' && s.compare(i, 4, "null") == 0) {
        i += 4;
        return JsonValue();
    } else if (std::isdigit(c) || c == '-' || c == '+') {
        return parseNumberToken(s, i);
    }
    throw JsonParseException(std::string("Unexpected character '") + c + "' at position " + std::to_string(i));
}

JsonValue JsonValue::parse(const std::string& jsonStr) {
    size_t i = 0;
    skipWhitespace(jsonStr, i);
    JsonValue root = parseValue(jsonStr, i);
    skipWhitespace(jsonStr, i);
    return root;
}
