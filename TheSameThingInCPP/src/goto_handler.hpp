#pragma once
#include <functional>
#include <string>

#include "response.hpp"

extern const char* const CHECKIP_COMMAND;

// Runs a shell command and returns its stdout with line endings normalised
// (lines joined by "\n", no trailing newline). Throws std::runtime_error on failure.
std::string run_command(const std::string& command);

// Port of gotosvc.App. The fetcher defaults to querying checkip.amazonaws.com.
Response goto_handler(const std::function<std::string()>& fetcher = [] { return run_command(CHECKIP_COMMAND); });
