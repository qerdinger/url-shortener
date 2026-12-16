// Model for a URL creation request (port of register.models.UrlCreation).
#pragma once

#include <optional>
#include <string>

namespace register_svc {

class UrlCreation {
public:
    // Throws std::invalid_argument("Cannot be parsed to URL") for invalid URLs.
    void set_url(const std::string& url);
    // Throws std::logic_error if the URL was never set.
    const std::string& url() const;
    std::string to_string() const;

private:
    std::optional<std::string> url_;
};

}  // namespace register_svc
