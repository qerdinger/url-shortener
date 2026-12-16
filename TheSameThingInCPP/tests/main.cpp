#include <iostream>

#include "tests/test_framework.hpp"

int main() {
    int failed = 0;
    for (const auto& t : testing::registry()) {
        try {
            t.second();
            std::cout << "[ OK ] " << t.first << "\n";
        } catch (const std::exception& e) {
            ++failed;
            std::cout << "[FAIL] " << t.first << ": " << e.what() << "\n";
        }
    }
    std::cout << testing::registry().size() - static_cast<std::size_t>(failed) << "/" << testing::registry().size() << " passed\n";
    return failed == 0 ? 0 : 1;
}
