#pragma once
#include <optional>
#include <string>

#include "response.hpp"

namespace register_svc {

svc::Response handler(const std::optional<std::string>& body);

}  // namespace register_svc
