// Tiny dependency-free unit test framework.
#pragma once

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace testing {

struct Failure : std::runtime_error {
    using std::runtime_error::runtime_error;
};

inline std::vector<std::pair<std::string, std::function<void()>>>& registry() {
    static std::vector<std::pair<std::string, std::function<void()>>> r;
    return r;
}

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) { registry().emplace_back(name, std::move(fn)); }
};

}  // namespace testing

#define TEST(name)                                                        \
    static void test_##name();                                            \
    static const testing::Registrar registrar_##name(#name, test_##name); \
    static void test_##name()

#define CHECK(cond)                                                                           \
    do {                                                                                      \
        if (!(cond))                                                                          \
            throw testing::Failure(std::string(__FILE__) + ":" + std::to_string(__LINE__) +   \
                                   ": CHECK failed: " #cond);                                 \
    } while (0)

#define CHECK_EQ(a, b) CHECK((a) == (b))

#define CHECK_THROWS(expr, ExType)      \
    do {                                \
        bool thrown_ = false;           \
        try {                           \
            (void)(expr);               \
        } catch (const ExType&) {       \
            thrown_ = true;             \
        }                               \
        CHECK(thrown_);                 \
    } while (0)
