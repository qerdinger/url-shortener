CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O0 -g -Wall -Wextra -Werror
COV_FLAGS = --coverage

SRCS      = goto_svc/app.cpp register_svc/app.cpp register_svc/json.cpp register_svc/models/url_creation.cpp
TEST_SRCS = tests/main.cpp tests/goto_svc/app_test.cpp tests/register_svc/app_test.cpp
OBJS      = $(patsubst %.cpp,build/%.o,$(SRCS) $(TEST_SRCS))
RUNNER    = build/test_runner

.PHONY: test coverage clean

test: $(RUNNER)
	$(RUNNER)

$(RUNNER): $(OBJS)
	$(CXX) $(COV_FLAGS) -o $@ $^

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(COV_FLAGS) -I. -c $< -o $@

# Runs the tests and fails unless every library source file has 100% line coverage.
coverage: clean test
	./coverage.sh

clean:
	rm -rf build
