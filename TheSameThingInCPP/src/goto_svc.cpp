#include "goto_svc.hpp"

#include <stdexcept>

namespace goto_svc {

std::string normaliseLines(const std::string& raw) {
    std::string out;
    std::string line;
    bool first = true;
    auto flush = [&]() {
        if (!first) out += '\n';
        out += line;
        line.clear();
        first = false;
    };
    for (size_t i = 0; i < raw.size(); ++i) {
        char c = raw[i];
        if (c == '\r') {
            flush();
            if (i + 1 < raw.size() && raw[i + 1] == '\n') ++i;
        } else if (c == '\n') {
            flush();
        } else {
            line += c;
        }
    }
    if (!line.empty()) flush();
    return out;
}

svc::Response handler(const Fetcher& fetch) {
    svc::Response response;
    response.headers = svc::defaultHeaders();
    try {
        std::string contents = normaliseLines(fetch(CHECKIP_URL));
        response.body = "{ \"message\": \"hello world\", \"location\": \"" +
                        contents + "\" }";
        response.statusCode = 200;
    } catch (const std::runtime_error&) {
        response.body = "{}";
        response.statusCode = 500;
    }
    return response;
}

}  // namespace goto_svc
