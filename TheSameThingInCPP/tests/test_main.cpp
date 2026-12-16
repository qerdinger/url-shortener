// Tiny dependency-free test runner.
#include <cstdio>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../src/goto_handler.hpp"
#include "../src/json.hpp"
#include "../src/register_handler.hpp"
#include "../src/url_creation.hpp"

static int failures = 0;
static std::vector<std::pair<std::string, std::function<void()>>>& tests() {
    static std::vector<std::pair<std::string, std::function<void()>>> t;
    return t;
}
struct Reg {
    Reg(const char* n, std::function<void()> f) { tests().emplace_back(n, std::move(f)); }
};
#define TEST(name) \
    static void name(); \
    static Reg reg_##name(#name, name); \
    static void name()
#define CHECK(cond) \
    do { if (!(cond)) { ++failures; std::printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)
#define CHECK_EQ(a, b) CHECK((a) == (b))

template <typename E, typename F>
static bool throws(F f) {
    try { f(); } catch (const E&) { return true; } catch (...) { return false; }
    return false;
}

// ---- json ----
TEST(json_scalars) {
    CHECK(json::parse("null").type == json::Value::Type::Null);
    CHECK(json::parse(" true ").boolean);
    CHECK(!json::parse("false").boolean);
    json::Value n = json::parse("-1.5e+3");
    CHECK(n.type == json::Value::Type::Number);
    CHECK_EQ(n.str, "-1.5e+3");
}
TEST(json_string_escapes) {
    json::Value v = json::parse(R"("a\"\\\/\b\f\n\r\t\u0041\u00e9\u20AC")");
    CHECK_EQ(v.str, std::string("a\"\\/\b\f\n\r\tA") + "\xC3\xA9" + "\xE2\x82\xAC");
}
TEST(json_containers) {
    json::Value a = json::parse("[1, \"x\", [], {}]");
    CHECK_EQ(a.array.size(), 4u);
    json::Value o = json::parse(R"({"k": [true], "j": null})");
    CHECK_EQ(o.object.size(), 2u);
    CHECK(o.object["k"].array[0].boolean);
}
TEST(json_errors) {
    const char* bad[] = {"",      "{",       "[1",     "[1 2]",   "{\"a\" 1}", "{1:2}",   "{\"a\":1 \"b\":2}",
                         "tru",   "x",       "\"abc",  "\"a\\",   "\"\\q\"",   "\"\\u12", "\"\\u12G4\"",
                         "1 2",   "{\"a\":}"};
    for (const char* b : bad) CHECK(throws<std::runtime_error>([&] { json::parse(b); }));
}

// ---- UrlCreation ----
TEST(url_set_and_get) {
    UrlCreation u;
    u.set_url("http://a.b/c");
    CHECK_EQ(u.url(), "http://a.b/c");
    CHECK_EQ(u.to_string(), "UrlCreation{url='http://a.b/c'}");
    u.set_url("https://host?q=1");
    CHECK_EQ(u.url(), "https://host?q=1");
}
TEST(url_unset) {
    UrlCreation u;
    CHECK_EQ(u.to_string(), "UrlCreation{url='None'}");
    CHECK(throws<std::logic_error>([&] { u.url(); }));
}
TEST(url_invalid) {
    for (const char* bad : {"not a url", "nohost", "http://", "http:///x", "://x", "http://a b", ""}) {
        UrlCreation u;
        CHECK(throws<std::invalid_argument>([&] { u.set_url(bad); }));
    }
}

// ---- register handler ----
TEST(register_valid) {
    Response r = register_handler(std::string(R"({"url": "https://example.com/path?q=1"})"));
    CHECK_EQ(r.status_code, 201);
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.headers["X-Custom-Header"], "application/json");
    CHECK_EQ(r.body, "{url: {https://example.com/path?q=1}}");
}
TEST(register_errors) {
    for (const char* b : {R"({"url": "not a url"})", "{not json", "{}", "[]", R"({"url": 5})"}) {
        Response r = register_handler(std::string(b));
        CHECK_EQ(r.status_code, 500);
        CHECK(r.body.rfind("Error whilst parsing body! err=[", 0) == 0);
    }
    CHECK_EQ(register_handler(std::nullopt).status_code, 500);
}

// ---- goto handler ----
TEST(goto_success) {
    Response r = goto_handler([] { return std::string("1.2.3.4"); });
    CHECK_EQ(r.status_code, 200);
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.body, "{ \"message\": \"hello world\", \"location\": \"1.2.3.4\" }");
}
TEST(goto_failure) {
    Response r = goto_handler([]() -> std::string { throw std::runtime_error("down"); });
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "{}");
}
TEST(goto_default_fetcher_uses_checkip_command) {
    CHECK_EQ(std::string(CHECKIP_COMMAND), "curl -fsS https://checkip.amazonaws.com");
    // Invoking the default fetcher must never escape an exception, online or not.
    Response r = goto_handler();
    CHECK(r.status_code == 200 || r.status_code == 500);
}
TEST(run_command_normalises_line_endings) {
    CHECK_EQ(run_command("printf '1.2.3.4\\r\\n'"), "1.2.3.4");
    CHECK_EQ(run_command("printf 'a\\n\\nb\\rc\\n'"), "a\n\nb\nc");
    CHECK_EQ(run_command("printf '\\na'"), "\na");
    CHECK_EQ(run_command("true"), "");
}
TEST(run_command_failure) {
    CHECK(throws<std::runtime_error>([] { run_command("exit 3"); }));
}

int main() {
    for (auto& t : tests()) {
        int before = failures;
        t.second();
        std::printf("%s %s\n", failures == before ? "ok  " : "FAIL", t.first.c_str());
    }
    std::printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
