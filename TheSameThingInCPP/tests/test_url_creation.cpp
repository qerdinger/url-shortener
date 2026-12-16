#include <stdexcept>

#include "test_framework.hpp"
#include "url_creation.hpp"

using svc::UrlCreation;

TEST(url_valid) {
    UrlCreation u;
    u.set_url("https://example.com/a?b=c");
    CHECK_EQ(u.url(), "https://example.com/a?b=c");
    CHECK_EQ(u.to_string(), "UrlCreation{url='https://example.com/a?b=c'}");
}

TEST(url_invalid_variants) {
    for (const char* bad : {"", "not a url", "example.com", "1http://x.com", "://x.com",
                            "http:///path", "http://", "http://a b.com", "ht tp://x.com"}) {
        UrlCreation u;
        CHECK_THROWS(u.set_url(bad), std::invalid_argument);
    }
}

TEST(url_error_message) {
    UrlCreation u;
    try {
        u.set_url("nope");
        CHECK(false);
    } catch (const std::invalid_argument& e) {
        CHECK_EQ(std::string(e.what()), "Cannot be parsed to URL");
    }
}

TEST(url_unset) {
    UrlCreation u;
    CHECK_THROWS(u.url(), std::logic_error);
    CHECK_EQ(u.to_string(), "UrlCreation{url='null'}");
}
