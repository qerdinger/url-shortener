// Register Lambda handler (port of register.App).
#pragma once

#include <map>
#include <optional>
#include <string>

namespace register_svc {

struct Response {
    std::map<std::string, std::string> headers;
    std::string body;
    int status_code = 0;
};

// `body` is the raw request body; std::nullopt models a missing body.
Response handler(const std::optional<std::string>& body);

}  // namespace register_svc
