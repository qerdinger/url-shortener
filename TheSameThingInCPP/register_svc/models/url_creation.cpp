#include "register_svc/models/url_creation.hpp"

#include <cctype>
#include <cstring>
#include <stdexcept>

namespace register_svc {

void UrlCreation::set_url(const std::string& url) {
    const auto invalid = [] { return std::invalid_argument("Cannot be parsed to URL"); };
    for (char c : url) {
        if (std::isspace(static_cast<unsigned char>(c))) throw invalid();
    }
    const std::size_t sep = url.find("://");
    if (sep == std::string::npos || sep == 0) throw invalid();
    for (std::size_t k = 0; k < sep; ++k) {
        const unsigned char c = static_cast<unsigned char>(url[k]);
        const bool ok = std::isalpha(c) || (k > 0 && (std::isalnum(c) || std::strchr("+-.", c) != nullptr));
        if (!ok) throw invalid();
    }
    const std::size_t host_start = sep + 3;
    if (host_start >= url.size() || std::strchr("/?#", url[host_start]) != nullptr) throw invalid();
    url_ = url;
}

const std::string& UrlCreation::url() const {
    if (!url_) throw std::logic_error("url was never set");
    return *url_;
}

std::string UrlCreation::to_string() const {
    return "UrlCreation{url='" + (url_ ? *url_ : std::string("None")) + "'}";
}

}  // namespace register_svc
