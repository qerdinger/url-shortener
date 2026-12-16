#include "goto_svc/app.hpp"

#include <cstdio>
#include <memory>
#include <vector>

namespace goto_svc {

const char* const CHECKIP_URL = "https://checkip.amazonaws.com";

namespace {

std::string g_tool = "curl -fsS";

std::string join_lines(const std::string& text) {
    std::vector<std::string> lines;
    std::string current;
    bool pending = false;  // true when `current` holds an unterminated line
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (c == '\r' || c == '\n') {
            if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') ++i;
            lines.push_back(current);
            current.clear();
            pending = false;
        } else {
            current += c;
            pending = true;
        }
    }
    if (pending) lines.push_back(current);
    std::string out;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) out += '\n';
        out += lines[i];
    }
    return out;
}

}  // namespace

std::string get_page_contents(const std::string& address, const std::string& tool) {
    const std::string cmd = tool + " '" + address + "' 2>/dev/null";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (pipe == nullptr) throw IoError("cannot run fetch command");
    std::string raw;
    char buf[256];
    std::size_t n;
    while ((n = std::fread(buf, 1, sizeof buf, pipe)) > 0) raw.append(buf, n);
    if (pclose(pipe) != 0) throw IoError("fetch failed: " + address);
    return join_lines(raw);
}

std::string set_fetch_tool(const std::string& tool) {
    std::string old = g_tool;
    g_tool = tool;
    return old;
}

Response handler() {
    Response response;
    response.headers = {{"Content-Type", "application/json"},
                        {"X-Custom-Header", "application/json"}};
    try {
        std::string contents = get_page_contents(CHECKIP_URL, g_tool);
        response.body = "{ \"message\": \"hello world\", \"location\": \"" + contents + "\" }";
        response.status_code = 200;
    } catch (const IoError&) {
        response.body = "{}";
        response.status_code = 500;
    }
    return response;
}

}  // namespace goto_svc
