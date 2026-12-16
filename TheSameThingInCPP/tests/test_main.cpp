#include "test_framework.hpp"

int main() {
    for (const auto& c : t::registry()) {
        std::cout << "[ RUN ] " << c.name << "\n";
        c.fn();
    }
    std::cout << t::registry().size() << " tests, " << t::failures() << " failed checks\n";
    return t::failures() == 0 ? 0 : 1;
}
