#include "goto_handler.hpp"

#include <cstdio>
#include <stdexcept>

const char* const CHECKIP_COMMAND = "curl -fsS https://checkip.amazonaws.com";

std::string run_command(const std::string& command) {
    FILE* pipe = popen(command.c_str(), "r");
    if (pipe == nullptr) { throw std::runtime_error("cannot run command"); }
    std::string raw;
    char buf[256];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, pipe)) > 0) raw.append(buf, n);
    if (pclose(pipe) != 0) throw std::runtime_error("command failed");

    // Equivalent of "\n".join(text.splitlines()).
    std::string out;
    bool first = true;
    size_t i = 0;
    while (i < raw.size()) {
        size_t end = raw.find_first_of("\r\n", i);
        if (end == std::string::npos) end = raw.size();
        if (!first) out += '\n';
        first = false;
        out.append(raw, i, end - i);
        i = end;
        if (i < raw.size() && raw[i] == '\r') ++i;
        if (i < raw.size() && raw[i] == '\n') ++i;
    }
    return out;
}

Response goto_handler(const std::function<std::string()>& fetcher) {
    Response response;
    response.headers = default_headers();
    try {
        std::string contents = fetcher();
        response.body = "{ \"message\": \"hello world\", \"location\": \"" + contents + "\" }";
        response.status_code = 200;
    } catch (const std::runtime_error&) {
        response.body = "{}";
        response.status_code = 500;
    }
    return response;
}
