#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "goto_app.hpp"
#include "test_framework.hpp"

using namespace svc;

TEST(normalise_lines_cases) {
    CHECK_EQ(normalise_lines(""), "");
    CHECK_EQ(normalise_lines("1.2.3.4\r\n"), "1.2.3.4");
    CHECK_EQ(normalise_lines("a\nb"), "a\nb");
    CHECK_EQ(normalise_lines("a\r\nb\rc\n\nd\n"), "a\nb\nc\n\nd");
    CHECK_EQ(normalise_lines("a\r"), "a");
}

TEST(get_page_contents_uses_opener) {
    std::string seen;
    auto out = get_page_contents("http://x", [&](const std::string& a) {
        seen = a;
        return std::string("1.2.3.4\r\n");
    });
    CHECK_EQ(out, "1.2.3.4");
    CHECK_EQ(seen, "http://x");
}

TEST(goto_success) {
    std::string seen;
    auto r = goto_handler([&](const std::string& a) {
        seen = a;
        return std::string("1.2.3.4\n");
    });
    CHECK_EQ(seen, "https://checkip.amazonaws.com");
    CHECK_EQ(r.status_code, 200);
    CHECK_EQ(r.headers["Content-Type"], "application/json");
    CHECK_EQ(r.headers["X-Custom-Header"], "application/json");
    CHECK_EQ(r.body, "{ \"message\": \"hello world\", \"location\": \"1.2.3.4\" }");
}

TEST(goto_io_error) {
    auto r = goto_handler([](const std::string&) -> std::string { throw std::runtime_error("down"); });
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "{}");
}

TEST(curl_opener_file_roundtrip) {
    const std::string path = (std::filesystem::temp_directory_path() / "goto_test_tmp.txt").string();
    {
        std::ofstream f(path);
        f << "hello\nworld\n";
    }
    CHECK_EQ(curl_opener("file://" + path), "hello\nworld\n");
    std::remove(path.c_str());
}

TEST(curl_opener_rejects_quote) {
    CHECK_THROWS(curl_opener("http://x/'; rm -rf /"), std::runtime_error);
}

TEST(curl_opener_failure) {
    CHECK_THROWS(curl_opener("file:///definitely/not/here"), std::runtime_error);
}
