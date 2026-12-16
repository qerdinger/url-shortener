#include "url_creation.hpp"

#include <regex>
#include <stdexcept>

namespace svc {

void UrlCreation::set_url(const std::string& url) {
    // scheme "://" non-empty authority, no whitespace anywhere.
    static const std::regex re(R"(^[A-Za-z][A-Za-z0-9+.\-]*://[^/?#\s][^\s]*$)");
    if (!std::regex_match(url, re)) {
        throw std::invalid_argument("Cannot be parsed to URL");
    }
    url_ = url;
}

const std::string& UrlCreation::url() const {
    if (!url_) {
        throw std::logic_error("url is not set");
    }
    return *url_;
}

std::string UrlCreation::to_string() const {
    return "UrlCreation{url='" + url_.value_or("null") + "'}";
}

}  // namespace svc
