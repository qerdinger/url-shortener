#pragma once
#include <optional>
#include <string>

namespace svc {

// Port of register.models.UrlCreation.
class UrlCreation {
public:
    // Throws std::invalid_argument("Cannot be parsed to URL") on bad input.
    void set_url(const std::string& url);
    // Throws std::logic_error if the URL was never set.
    const std::string& url() const;
    std::string to_string() const;

private:
    std::optional<std::string> url_;
};

}  // namespace svc
