#include "url_creation.hpp"

#include <cctype>
#include <stdexcept>

namespace register_svc {

bool isValidUrl(const std::string& url) {
    for (unsigned char c : url) {
        if (std::isspace(c)) return false;
    }
    size_t colon = url.find(':');
    if (colon == std::string::npos || colon == 0) return false;
    if (!std::isalpha(static_cast<unsigned char>(url[0]))) return false;
    for (size_t i = 1; i < colon; ++i) {
        unsigned char c = url[i];
        if (!std::isalnum(c) && c != '+' && c != '-' && c != '.') return false;
    }
    if (url.compare(colon + 1, 2, "//") != 0) return false;
    size_t start = colon + 3;
    size_t end = url.find_first_of("/?#", start);
    if (end == std::string::npos) end = url.size();
    return end > start;
}

void UrlCreation::setUrl(const std::string& url) {
    if (!isValidUrl(url)) throw std::invalid_argument("Cannot be parsed to URL");
    url_ = url;
}

const std::string& UrlCreation::url() const {
    if (!url_) throw std::logic_error("url not set");
    return *url_;
}

std::string UrlCreation::toString() const {
    return "UrlCreation{url='" + (url_ ? *url_ : std::string("None")) + "'}";
}

}  // namespace register_svc
