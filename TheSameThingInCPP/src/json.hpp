#pragma once
// Minimal JSON parser (just enough for the register service request body).
#include <map>
#include <string>
#include <vector>

namespace json {

struct Value {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    std::string str;                   // String payload / raw Number text
    bool boolean = false;              // Bool payload
    std::vector<Value> array;          // Array items
    std::map<std::string, Value> object;  // Object members
};

// Throws std::runtime_error on malformed input.
Value parse(const std::string& text);

}  // namespace json
