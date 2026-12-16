CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Iinclude
LIB_SRC := src/goto_svc.cpp src/register_svc.cpp src/url_creation.cpp src/json.cpp

all: build/app

build/app: $(LIB_SRC) src/main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O2 $^ -lcurl -o $@

build/tests: $(LIB_SRC) tests/test_main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) -O0 -g --coverage $^ -o $@

test: build/tests
	./build/tests

# Runs tests, then fails unless every line and branch of src/ (except
# main.cpp, the network entry point) is covered.
coverage: clean
	$(MAKE) test
	./check_coverage.sh

clean:
	rm -rf build *.gcov

.PHONY: all test coverage clean
