#pragma once
#include <functional>
#include <string>

#include "response.hpp"

namespace svc {

// Fetches an address; throws std::runtime_error on I/O failure.
using Opener = std::function<std::string(const std::string&)>;

// Default opener: shells out to `curl` (supports https:// and file://).
std::string curl_opener(const std::string& address);

// Joins lines with "\n" (like Python's "\n".join(text.splitlines())).
std::string normalise_lines(const std::string& text);

std::string get_page_contents(const std::string& address, const Opener& open);

// Port of gotosvc.App#handleRequest.
Response goto_handler(const Opener& open = curl_opener);

}  // namespace svc
