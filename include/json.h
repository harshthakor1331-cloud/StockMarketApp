// Simple JSON builder for the trading app
#ifndef SIMPLE_JSON_H
#define SIMPLE_JSON_H

#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <iomanip>

namespace json {

class Value {
public:
    static std::string escape(const std::string& s) {
        std::string result;
        for (char c : s) {
            switch (c) {
                case '"': result += "\\\""; break;
                case '\\': result += "\\\\"; break;
                case '\n': result += "\\n"; break;
                case '\r': result += "\\r"; break;
                case '\t': result += "\\t"; break;
                default: result += c;
            }
        }
        return result;
    }
};

class Object {
    std::vector<std::pair<std::string, std::string>> items;
public:
    Object& add(const std::string& key, const std::string& value) {
        items.push_back({key, "\"" + Value::escape(value) + "\""});
        return *this;
    }

    Object& add(const std::string& key, const char* value) {
        items.push_back({key, "\"" + Value::escape(std::string(value)) + "\""});
        return *this;
    }

    Object& add(const std::string& key, double value) {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(8) << value;
        items.push_back({key, ss.str()});
        return *this;
    }

    Object& add(const std::string& key, int value) {
        items.push_back({key, std::to_string(value)});
        return *this;
    }

    Object& add(const std::string& key, bool value) {
        items.push_back({key, value ? "true" : "false"});
        return *this;
    }
    
    Object& addRaw(const std::string& key, const std::string& rawJson) {
        items.push_back({key, rawJson});
        return *this;
    }
    
    std::string str() const {
        std::ostringstream ss;
        ss << "{";
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) ss << ",";
            ss << "\"" << items[i].first << "\":" << items[i].second;
        }
        ss << "}";
        return ss.str();
    }
};

class Array {
    std::vector<std::string> items;
public:
    Array& add(const std::string& json) {
        items.push_back(json);
        return *this;
    }
    
    Array& add(const Object& obj) {
        items.push_back(obj.str());
        return *this;
    }
    
    std::string str() const {
        std::ostringstream ss;
        ss << "[";
        for (size_t i = 0; i < items.size(); i++) {
            if (i > 0) ss << ",";
            ss << items[i];
        }
        ss << "]";
        return ss.str();
    }
};

// Simple JSON parser for request bodies - handles both quoted and unquoted keys/values
inline std::map<std::string, std::string> parse(const std::string& jsonStr) {
    std::map<std::string, std::string> result;
    std::string s = jsonStr;

    // Remove whitespace and braces
    size_t start = s.find('{');
    size_t end = s.rfind('}');
    if (start == std::string::npos || end == std::string::npos) return result;
    s = s.substr(start + 1, end - start - 1);

    // Parse key-value pairs
    size_t pos = 0;
    while (pos < s.length()) {
        // Skip whitespace
        while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) pos++;
        if (pos >= s.length()) break;

        // Find key (may or may not be quoted)
        std::string key;
        if (s[pos] == '"') {
            size_t keyEnd = s.find('"', pos + 1);
            if (keyEnd == std::string::npos) break;
            key = s.substr(pos + 1, keyEnd - pos - 1);
            pos = keyEnd + 1;
        } else {
            // Unquoted key - read until colon
            size_t keyEnd = s.find_first_of(":,}", pos);
            if (keyEnd == std::string::npos) break;
            key = s.substr(pos, keyEnd - pos);
            // Trim whitespace
            while (!key.empty() && (key.back() == ' ' || key.back() == '\t')) key.pop_back();
            pos = keyEnd;
        }

        // Skip whitespace and find colon
        while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t')) pos++;
        if (pos >= s.length() || s[pos] != ':') break;
        pos++; // skip colon

        // Skip whitespace
        while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t')) pos++;
        if (pos >= s.length()) break;

        // Find value (may or may not be quoted)
        std::string value;
        if (s[pos] == '"') {
            size_t valEnd = s.find('"', pos + 1);
            if (valEnd == std::string::npos) break;
            value = s.substr(pos + 1, valEnd - pos - 1);
            pos = valEnd + 1;
        } else {
            // Unquoted value - read until comma or end
            size_t valEnd = s.find_first_of(",}", pos);
            if (valEnd == std::string::npos) valEnd = s.length();
            value = s.substr(pos, valEnd - pos);
            // Trim whitespace
            while (!value.empty() && (value.back() == ' ' || value.back() == '\t')) value.pop_back();
            pos = valEnd;
        }

        result[key] = value;

        // Skip to next pair
        while (pos < s.length() && s[pos] != ',') pos++;
        if (pos < s.length()) pos++; // skip comma
    }

    return result;
}

} // namespace json

#endif // SIMPLE_JSON_H

