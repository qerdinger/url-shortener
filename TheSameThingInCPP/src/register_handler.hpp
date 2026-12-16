#pragma once
#include <optional>
#include <string>

#include "response.hpp"

// Port of register.App: `body` is the raw request body (nullopt when absent).
Response register_handler(const std::optional<std::string>& body);
