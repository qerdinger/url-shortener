#include "register_svc/app.hpp"
#include "register_svc/json.hpp"
#include "register_svc/models/url_creation.hpp"
#include "tests/test_framework.hpp"

using namespace register_svc;

static Response call(const std::string& body) { return handler(body); }

TEST(register_valid_url) {
    Response r = call("{\"url\": \"https://example.com/path?q=1\"}");
    CHECK_EQ(r.status_code, 201);
    CHECK_EQ(r.headers.at("Content-Type"), "application/json");
    CHECK_EQ(r.headers.at("X-Custom-Header"), "application/json");
    CHECK_EQ(r.body, "{url: {https://example.com/path?q=1}}");
}

TEST(register_invalid_url) {
    Response r = call("{\"url\": \"not a url\"}");
    CHECK_EQ(r.status_code, 500);
    CHECK(r.body.find("Error whilst parsing body") == 0);
    CHECK(r.body.find("Cannot be parsed to URL") != std::string::npos);
}

TEST(register_non_string_url) { CHECK_EQ(call("{\"url\": 5}").status_code, 500); }
TEST(register_malformed_json) { CHECK_EQ(call("{not json").status_code, 500); }
TEST(register_missing_body) { CHECK_EQ(handler(std::nullopt).status_code, 500); }
TEST(register_empty_object) { CHECK_EQ(call("{}").status_code, 500); }
TEST(register_non_object_json) { CHECK_EQ(call("[1,2]").status_code, 500); }

TEST(url_set_and_get) {
    UrlCreation u;
    u.set_url("http://a.b/c");
    CHECK_EQ(u.url(), "http://a.b/c");
    CHECK_EQ(u.to_string(), "UrlCreation{url='http://a.b/c'}");
    u.set_url("git+ssh://h");
    CHECK_EQ(u.url(), "git+ssh://h");
}

TEST(url_unset) {
    UrlCreation u;
    CHECK_EQ(u.to_string(), "UrlCreation{url='None'}");
    CHECK_THROWS(u.url(), std::logic_error);
}

TEST(url_invalid_values) {
    for (const char* s : {"not a url", "nohost", "://x", "1http://a", "ht!tp://a", "http://", "http:///p",
                            "http://?q", "http://#f", "http://a b", ""}) {
        UrlCreation u;
        CHECK_THROWS(u.set_url(s), std::invalid_argument);
    }
}

// ---- JSON parser ----

using json::Value;

static void bad(const char* text) { CHECK_THROWS(json::parse(text), json::ParseError); }

TEST(json_scalars) {
    CHECK(json::parse("null").type == Value::Type::Null);
    CHECK(json::parse(" true ").type == Value::Type::Bool);
    CHECK(json::parse("false").type == Value::Type::Bool);
    CHECK(json::parse("-12").type == Value::Type::Number);
    CHECK(json::parse("1.5").type == Value::Type::Number);
    CHECK(json::parse("1e5").type == Value::Type::Number);
    CHECK(json::parse("1E+5").type == Value::Type::Number);
    CHECK(json::parse("2e-3").type == Value::Type::Number);
}

TEST(json_strings) {
    CHECK_EQ(json::parse("\"a\\\"\\\\\\/\\b\\f\\n\\r\\t\"").str, "a\"\\/\b\f\n\r\t");
    CHECK_EQ(json::parse("\"\\u0041\"").str, "A");
    CHECK_EQ(json::parse("\"\\u00e9\"").str, "\xC3\xA9");
    CHECK_EQ(json::parse("\"\\u20AC\"").str, "\xE2\x82\xAC");
    CHECK_EQ(json::parse("\"plain\"").str, "plain");
}

TEST(json_containers) {
    Value a = json::parse("[1, \"x\", [], {}]");
    CHECK(a.type == Value::Type::Array);
    CHECK_EQ(a.arr.size(), 4u);
    CHECK(json::parse("[]").arr.empty());
    Value o = json::parse("{\"k\": \"v\", \"n\": {\"z\": null}}");
    CHECK(o.type == Value::Type::Object);
    CHECK_EQ(o.obj.at("k").str, "v");
    CHECK(o.obj.at("n").obj.at("z").type == Value::Type::Null);
    CHECK(json::parse("{}").obj.empty());
}

TEST(json_errors) {
    bad("");
    bad("   ");
    bad("tru");
    bad("nul");
    bad("x");
    bad("-");
    bad("1.");
    bad("1e");
    bad("1e+");
    bad("1 2");
    bad("\"abc");
    bad("\"abc\\");
    bad("\"\\x\"");
    bad("\"\\u12\"");
    bad("\"\\u12G4\"");
    bad("\"a\nb\"");
    bad("[1,");
    bad("[1 2]");
    bad("[1");
    bad("{");
    bad("{1:2}");
    bad("{\"a\" 1}");
    bad("{\"a\":1 \"b\":2}");
    bad("{\"a\":}");
}
