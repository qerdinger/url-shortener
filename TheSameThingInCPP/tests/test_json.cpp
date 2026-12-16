#include <stdexcept>

#include "json.hpp"
#include "test_framework.hpp"

using svc::JsonValue;
using svc::parse_json;
using K = svc::JsonValue::Kind;

TEST(json_scalars) {
    CHECK(parse_json("null").kind == K::Null);
    CHECK(parse_json("true").kind == K::Bool);
    CHECK(parse_json(" false ").kind == K::Bool);
    CHECK(parse_json("-12.5e+3").kind == K::Number);
    CHECK_EQ(parse_json("\"hi\"").str, "hi");
}

TEST(json_object_and_array) {
    JsonValue v = parse_json(R"({"a": 1, "url": "x", "l": [1, [2], {"k": null}], "e": {}, "ea": []})");
    CHECK(v.kind == K::Object);
    CHECK_EQ(v.obj.size(), 5u);
    CHECK_EQ(v.obj["url"].str, "x");
    CHECK(v.obj["l"].kind == K::Array);
    CHECK(v.obj["e"].kind == K::Object);
    CHECK(v.obj["ea"].kind == K::Array);
}

TEST(json_string_escapes) {
    CHECK_EQ(parse_json(R"("\"\\\/\b\f\n\r\t")").str, "\"\\/\b\f\n\r\t");
    CHECK_EQ(parse_json(R"("\u0041")").str, "A");
    CHECK_EQ(parse_json(R"("\u00e9")").str, "\xC3\xA9");
    CHECK_EQ(parse_json(R"("\u20AC")").str, "\xE2\x82\xAC");
}

TEST(json_errors) {
    for (const char* bad : {"", "   ", "{", "[1", "[1 2]", "{\"a\" 1}", "{\"a\":1,}", "{1:2}", "{\"a\":1 \"b\":2}",
                            "tru", "nul", "fals", "@", "\"abc", "\"abc\\", "\"\\q\"", "\"\\u12\"", "\"\\u12g4\"",
                            "1 2", "[", "{\"a\"", "{\"a\":"}) {
        CHECK_THROWS(parse_json(bad), std::invalid_argument);
    }
}
