#pragma once
#include <functional>
#include <string>

#include "response.hpp"

namespace goto_svc {

constexpr const char* CHECKIP_URL = "https://checkip.amazonaws.com";

// Fetches the page at `address`; throws std::runtime_error on I/O failure.
using Fetcher = std::function<std::string(const std::string& address)>;

// Joins lines with "\n" (drops trailing newline, normalises CRLF).
std::string normaliseLines(const std::string& raw);

svc::Response handler(const Fetcher& fetch);

}  // namespace goto_svc
