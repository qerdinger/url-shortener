#include <cstdio>
#include <fstream>

#include "goto_svc/app.hpp"
#include "tests/test_framework.hpp"

using namespace goto_svc;

namespace {
// Restores the fetch tool when leaving scope.
struct ToolGuard {
    std::string old;
    explicit ToolGuard(const std::string& tool) : old(set_fetch_tool(tool)) {}
    ~ToolGuard() { set_fetch_tool(old); }
};
}  // namespace

TEST(goto_normalises_line_endings) {
    const std::string path = "build/goto_page.txt";
    {
        std::ofstream f(path, std::ios::binary);
        f << "1.2.3.4\r\n";
    }
    CHECK_EQ(get_page_contents(path, "cat"), "1.2.3.4");
    {
        std::ofstream f(path, std::ios::binary);
        f << "a\rb\r\nc\nd";
    }
    CHECK_EQ(get_page_contents(path, "cat"), "a\nb\nc\nd");
    std::remove(path.c_str());
}

TEST(goto_empty_page) { CHECK_EQ(get_page_contents("/dev/null", "cat"), ""); }

TEST(goto_fetch_failure_throws) {
    CHECK_THROWS(get_page_contents("build/does-not-exist", "cat"), IoError);
}

TEST(goto_success) {
    ToolGuard g("printf '1.2.3.4\\r\\n' #");
    Response r = handler();
    CHECK_EQ(r.status_code, 200);
    CHECK_EQ(r.headers.at("Content-Type"), "application/json");
    CHECK_EQ(r.headers.at("X-Custom-Header"), "application/json");
    CHECK_EQ(r.body, "{ \"message\": \"hello world\", \"location\": \"1.2.3.4\" }");
}

TEST(goto_io_error) {
    ToolGuard g("false #");
    Response r = handler();
    CHECK_EQ(r.status_code, 500);
    CHECK_EQ(r.body, "{}");
    CHECK_EQ(r.headers.at("Content-Type"), "application/json");
}

TEST(goto_set_fetch_tool_returns_previous) {
    std::string a = set_fetch_tool("x");
    CHECK_EQ(set_fetch_tool(a), "x");
}
