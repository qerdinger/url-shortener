#pragma once
#include <optional>
#include <string>

#include "response.hpp"

namespace svc {

// Port of register.App#handleRequest; `body` is the request body (if any).
Response register_handler(const std::optional<std::string>& body);

}  // namespace svc
