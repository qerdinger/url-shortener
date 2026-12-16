#pragma once
#include <map>
#include <string>

namespace svc {

// Minimal API Gateway proxy response.
struct Response {
    int status_code = 0;
    std::map<std::string, std::string> headers;
    std::string body;
};

// Headers shared by both handlers.
inline std::map<std::string, std::string> default_headers() {
    return {{"Content-Type", "application/json"},
            {"X-Custom-Header", "application/json"}};
}

}  // namespace svc
