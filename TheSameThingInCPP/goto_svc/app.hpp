// GoTo Lambda handler (port of gotosvc.App).
#pragma once

#include <map>
#include <stdexcept>
#include <string>

namespace goto_svc {

struct IoError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Response {
    std::map<std::string, std::string> headers;
    std::string body;
    int status_code = 0;
};

extern const char* const CHECKIP_URL;

// Fetches `address` by running `<tool> '<address>'` and returns the output with
// every line terminator normalised to "\n" (and the trailing one removed).
// Throws IoError when the command cannot be run or exits non-zero.
std::string get_page_contents(const std::string& address, const std::string& tool = "curl -fsS");

// Overrides the command used by handler() to fetch the page; returns the old one.
std::string set_fetch_tool(const std::string& tool);

Response handler();

}  // namespace goto_svc
