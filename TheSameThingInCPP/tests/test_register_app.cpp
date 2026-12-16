#include "register_app.hpp"
#include "test_framework.hpp"

using svc::register_handler;

TEST(register_success) {
    auto r = register_handler(std::string(R"({"url": "https://example.com"})"));
    CHECK_EQ(r.status_code, 201);
    CHECK_EQ(r.body, "{url: {https://example.com}}");
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.headers["X-Custom-Header"], "application/json");
}

TEST(register_null_body) {
    auto r = register_handler(std::nullopt);
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "Error whilst parsing body! err=[body is null]");
}

TEST(register_bad_json) {
    CHECK_EQ(register_handler(std::string("{oops")).status_code, 500);
}

TEST(register_missing_url) {
    auto r = register_handler(std::string(R"({"message": "hello world"})"));
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "Error whilst parsing body! err=[url is not set]");
}

TEST(register_non_object_body) {
    CHECK_EQ(register_handler(std::string("[1]")).status_code, 500);
}

TEST(register_url_not_string) {
    auto r = register_handler(std::string(R"({"url": 5})"));
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "Error whilst parsing body! err=[url must be a string]");
}

TEST(register_invalid_url) {
    auto r = register_handler(std::string(R"({"url": "nope"})"));
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "Error whilst parsing body! err=[Cannot be parsed to URL]");
}
