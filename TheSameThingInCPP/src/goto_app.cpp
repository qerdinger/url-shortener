#include "goto_app.hpp"

#include <array>
#include <cstdio>
#include <stdexcept>
#include <vector>

namespace svc {

namespace {
const char* const kCheckIpUrl = "https://checkip.amazonaws.com";
}

std::string curl_opener(const std::string& address) {
    if (address.find('\'') != std::string::npos) {
        throw std::runtime_error("invalid address");
    }
    const std::string cmd = "curl -fsS --max-time 10 -- '" + address + "' 2>/dev/null";
    // popen only fails on fork/pipe exhaustion; sh reports curl failures via status.
    FILE* pipe = popen(cmd.c_str(), "r");
    std::string out;
    std::array<char, 256> buf;
    std::size_t n;
    while ((n = std::fread(buf.data(), 1, buf.size(), pipe)) > 0) {
        out.append(buf.data(), n);
    }
    int status = pclose(pipe);
    if (status != 0) {
        throw std::runtime_error("request failed");
    }
    return out;
}

std::string normalise_lines(const std::string& text) {
    std::vector<std::string> lines;
    std::string cur;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (c == '\r' || c == '\n') {
            lines.push_back(cur);
            cur.clear();
            if (c == '\r' && i + 1 < text.size() && text[i + 1] == '\n') ++i;
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) lines.push_back(cur);
    std::string out;
    for (std::size_t k = 0; k < lines.size(); ++k) {
        if (k > 0) out += '\n';
        out += lines[k];
    }
    return out;
}

std::string get_page_contents(const std::string& address, const Opener& open) {
    return normalise_lines(open(address));
}

Response goto_handler(const Opener& open) {
    Response response;
    response.headers = default_headers();
    try {
        const std::string contents = get_page_contents(kCheckIpUrl, open);
        response.body = "{ \"message\": \"hello world\", \"location\": \"" + contents + "\" }";
        response.status_code = 200;
    } catch (const std::runtime_error&) {
        response.body = "{}";
        response.status_code = 500;
    }
    return response;
}

}  // namespace svc
