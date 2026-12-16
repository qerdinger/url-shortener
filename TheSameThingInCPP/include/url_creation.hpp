#pragma once
#include <optional>
#include <string>

namespace register_svc {

class UrlCreation {
public:
    // Throws std::invalid_argument("Cannot be parsed to URL") if invalid.
    void setUrl(const std::string& url);
    // Throws std::logic_error if the url was never set.
    const std::string& url() const;
    std::string toString() const;

private:
    std::optional<std::string> url_;
};

bool isValidUrl(const std::string& url);

}  // namespace register_svc
