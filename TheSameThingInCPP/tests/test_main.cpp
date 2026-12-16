// Dependency-free unit tests (no gtest needed).
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "goto_svc.hpp"
#include "json.hpp"
#include "register_svc.hpp"
#include "url_creation.hpp"

static int failures = 0;
static std::vector<std::pair<std::string, std::function<void()>>>& registry() {
    static std::vector<std::pair<std::string, std::function<void()>>> r;
    return r;
}
struct Reg {
    Reg(const std::string& n, std::function<void()> f) { registry().push_back({n, f}); }
};
#define TEST(name)                          \
    static void name();                     \
    static Reg reg_##name(#name, name);     \
    static void name()
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            ++failures;                                                      \
            std::cerr << "  FAIL line " << __LINE__ << ": " #cond "\n";      \
        }                                                                    \
    } while (0)
#define CHECK_EQ(a, b) CHECK((a) == (b))
template <class E, class F>
static bool throws(F f) {
    try { f(); } catch (const E&) { return true; } catch (...) { return false; }
    return false;
}

using register_svc::UrlCreation;

static svc::Response reg(const std::string& body) { return register_svc::handler(body); }
static bool bad(const std::string& body) { return reg(body).statusCode == 500; }

// ---- goto ----
TEST(goto_normalise) {
    CHECK_EQ(goto_svc::normaliseLines("1.2.3.4\r\n"), "1.2.3.4");
    CHECK_EQ(goto_svc::normaliseLines("a\nb"), "a\nb");
    CHECK_EQ(goto_svc::normaliseLines("a\rb\r\nc\n"), "a\nb\nc");
    CHECK_EQ(goto_svc::normaliseLines(""), "");
}
TEST(goto_success) {
    std::string seen;
    auto r = goto_svc::handler([&](const std::string& a) { seen = a; return "1.2.3.4\n"; });
    CHECK_EQ(seen, "https://checkip.amazonaws.com");
    CHECK_EQ(r.statusCode, 200);
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.headers["X-Custom-Header"], "application/json");
    CHECK_EQ(r.body, "{ \"message\": \"hello world\", \"location\": \"1.2.3.4\" }");
}
TEST(goto_io_error) {
    auto r = goto_svc::handler([](const std::string&) -> std::string {
        throw std::runtime_error("down");
    });
    CHECK_EQ(r.statusCode, 500);
    CHECK_EQ(r.body, "{}");
}

// ---- register ----
TEST(register_valid) {
    auto r = reg("{\"url\": \"https://example.com/path?q=1\"}");
    CHECK_EQ(r.statusCode, 201);
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.body, "{url: {https://example.com/path?q=1}}");
}
TEST(register_errors) {
    CHECK(bad("{\"url\": \"not a url\"}"));
    CHECK(bad("{not json"));
    CHECK(bad("{}"));
    CHECK(bad("{\"url\": 5}"));
    CHECK(!register_svc::handler(std::nullopt).body.empty());
    CHECK_EQ(register_svc::handler(std::nullopt).statusCode, 500);
    CHECK_EQ(reg("{\"url\": \"nohost\"}").body,
             "Error whilst parsing body! err=[Cannot be parsed to URL]");
}

// ---- UrlCreation ----
TEST(url_creation) {
    UrlCreation u;
    CHECK_EQ(u.toString(), "UrlCreation{url='None'}");
    CHECK(throws<std::logic_error>([&] { u.url(); }));
    u.setUrl("http://a.b/c");
    CHECK_EQ(u.url(), "http://a.b/c");
    CHECK_EQ(u.toString(), "UrlCreation{url='http://a.b/c'}");
}
TEST(url_validation) {
    for (const char* s : {"not a url", "nohost", "http://", "http://a b", "", ":x",
                          "1http://a", "ht!tp://a", "http:/a", "http:///path",
                          "http://?q", "http:"})
        CHECK(!register_svc::isValidUrl(s));
    for (const char* s : {"http://a.b", "h+t-t.p://x/y", "https://a?x", "ftp://h#f", "a1://h"})
        CHECK(register_svc::isValidUrl(s));
    UrlCreation u;
    CHECK(throws<std::invalid_argument>([&] { u.setUrl("bad"); }));
}

// ---- JSON ----
TEST(json_valid) {
    auto m = json::parseObjectStrings(
        " {\"a\":\"x\", \"n\":-1.5, \"t\":true, \"f\":false, \"z\":null,"
        " \"arr\":[1,\"s\",[],{\"k\":\"v\"}], \"o\":{}, \"e\":\"\\\"\\\\\\/\\b\\f\\n\\r\\t\"} ");
    CHECK_EQ(m.size(), 2u);
    CHECK_EQ(m["a"], "x");
    CHECK_EQ(m["e"], "\"\\/\b\f\n\r\t");
    CHECK_EQ(json::parseObjectStrings("{}").size(), 0u);
    CHECK_EQ(json::parseObjectStrings("{\"n\":12}").size(), 0u);
}
TEST(json_unicode) {
    auto m = json::parseObjectStrings("{\"u\":\"\\u0041\\u00e9\\u20AC\\u00Ff\\u0aBc\"}");
    CHECK_EQ(m["u"], std::string("A\xC3\xA9\xE2\x82\xAC\xC3\xBF\xE0\xAA\xBC"));
}
TEST(json_invalid) {
    for (const char* s : {
             "", "[1]", "5", "{", "{} x", "{1:2}", "{\"a\"}", "{\"a\" 1}", "{\"a\":}",
             "{\"a\":1", "{\"a\":1,}", "{\"a\":\"x", "{\"a\":\"\\", "{\"a\":\"\\q\"}",
             "{\"a\":\"\\u12\"}", "{\"a\":\"\\u12G4\"}", "{\"a\":-}", "{\"a\":-x}",
             "{\"a\":1.}", "{\"a\":1.x}", "{\"a\":tru}", "{\"a\":[1 2]}", "{\"a\":[1,]}",
             "{\"a\":[}", "{\"a\":[1", "{\"a\":@}"})
        CHECK(throws<std::runtime_error>([&] { json::parseObjectStrings(s); }));
    std::string deep;
    for (int i = 0; i < 70; ++i) deep += "[";
    CHECK(bad("{\"a\":" + deep));
}

int main() {
    for (auto& t : registry()) {
        int before = failures;
        t.second();
        std::cout << (failures == before ? "ok   " : "FAIL ") << t.first << "\n";
    }
    std::cout << (failures ? "FAILED\n" : "ALL PASSED\n");
    return failures ? 1 : 0;
}
