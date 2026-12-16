#pragma once
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace t {

struct Case {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<Case>& registry() {
    static std::vector<Case> r;
    return r;
}

inline int& failures() {
    static int f = 0;
    return f;
}

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) { registry().push_back({name, std::move(fn)}); }
};

}  // namespace t

#define TEST(name)                                          \
    static void name();                                     \
    static t::Registrar registrar_##name(#name, name);      \
    static void name()

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            ++t::failures();                                                     \
            std::cerr << __FILE__ << ":" << __LINE__ << " CHECK failed: " #cond "\n"; \
        }                                                                        \
    } while (0)

#define CHECK_EQ(a, b) CHECK((a) == (b))

#define CHECK_THROWS(expr, type)       \
    do {                               \
        bool thrown_ = false;          \
        try {                          \
            expr;                      \
        } catch (const type&) {        \
            thrown_ = true;            \
        }                              \
        CHECK(thrown_);                \
    } while (0)
