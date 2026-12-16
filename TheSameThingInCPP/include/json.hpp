#pragma once
#include <map>
#include <string>

namespace svc {

// Tiny JSON value: arrays/scalars keep only their kind, strings keep text.
struct JsonValue {
    enum class Kind { Null, Bool, Number, String, Array, Object };
    Kind kind = Kind::Null;
    std::string str;
    std::map<std::string, JsonValue> obj;
};

// Throws std::invalid_argument on malformed input.
JsonValue parse_json(const std::string& text);

}  // namespace svc
