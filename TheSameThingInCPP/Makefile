CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O0 -g --coverage
SRCS := $(wildcard src/*.cpp)
BUILD := build

.PHONY: test coverage clean

test: $(BUILD)/run_tests
	$(BUILD)/run_tests

$(BUILD)/run_tests: $(SRCS) tests/test_main.cpp $(wildcard src/*.hpp)
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS) tests/test_main.cpp

# 100% line coverage of src/ is required.
coverage: clean test
	cd $(BUILD) && for f in $(notdir $(SRCS)); do gcov -o run_tests-$${f%.cpp}.gcda ../src/$$f >/dev/null; done
	python3 scripts/check_coverage.py

clean:
	$(RM) -r $(BUILD)
