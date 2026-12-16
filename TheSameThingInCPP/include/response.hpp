#pragma once
#include <map>
#include <string>

namespace svc {

struct Response {
    std::map<std::string, std::string> headers;
    std::string body;
    int statusCode = 0;
};

inline std::map<std::string, std::string> defaultHeaders() {
    return {{"Content-Type", "application/json"},
            {"X-Custom-Header", "application/json"}};
}

}  // namespace svc
