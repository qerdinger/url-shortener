#pragma once
#include <map>
#include <string>

namespace json {

// Validates `text` as a JSON document whose top level is an object, and
// returns its top-level string-valued members. Throws std::runtime_error.
std::map<std::string, std::string> parseObjectStrings(const std::string& text);

}  // namespace json
