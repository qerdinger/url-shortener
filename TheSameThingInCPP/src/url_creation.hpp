#pragma once
#include <string>

// Port of register.models.UrlCreation.
class UrlCreation {
public:
    // Throws std::invalid_argument("Cannot be parsed to URL") when not an absolute URL.
    void set_url(const std::string& url);
    // Throws std::logic_error when no URL was set (mirrors Java's NPE on url.toString()).
    std::string url() const;
    std::string to_string() const;

private:
    bool has_url_ = false;
    std::string url_;
};
