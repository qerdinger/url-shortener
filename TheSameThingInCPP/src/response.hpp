#pragma once
#include <map>
#include <string>

struct Response {
    std::map<std::string, std::string> headers;
    std::string body;
    int status_code = 0;
};

inline std::map<std::string, std::string> default_headers() {
    return {{"Content-Type", "application/json"}, {"X-Custom-Header", "application/json"}};
}
