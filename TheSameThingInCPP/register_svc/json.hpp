// Minimal JSON parser (enough to validate and inspect the request body).
#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace json {

struct ParseError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Value {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    std::string str;                    // String payload
    std::vector<Value> arr;             // Array payload
    std::map<std::string, Value> obj;   // Object payload
};

// Throws ParseError on malformed input.
Value parse(const std::string& text);

}  // namespace json
