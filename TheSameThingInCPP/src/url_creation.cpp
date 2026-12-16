#include "url_creation.hpp"

#include <cctype>
#include <stdexcept>

namespace {

bool is_valid_absolute_url(const std::string& s) {
    for (char c : s)
        if (std::isspace(static_cast<unsigned char>(c))) return false;
    size_t sep = s.find("://");
    if (sep == std::string::npos || sep == 0) return false;  // scheme required
    size_t host_start = sep + 3;
    size_t host_end = s.find_first_of("/?#", host_start);
    if (host_end == std::string::npos) host_end = s.size();
    return host_end > host_start;  // non-empty authority
}

}  // namespace

void UrlCreation::set_url(const std::string& url) {
    if (!is_valid_absolute_url(url)) throw std::invalid_argument("Cannot be parsed to URL");
    url_ = url;
    has_url_ = true;
}

std::string UrlCreation::url() const {
    if (!has_url_) throw std::logic_error("url is not set");
    return url_;
}

std::string UrlCreation::to_string() const {
    return "UrlCreation{url='" + (has_url_ ? url_ : std::string("None")) + "'}";
}
