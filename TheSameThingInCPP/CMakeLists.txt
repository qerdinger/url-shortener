cmake_minimum_required(VERSION 3.16)
project(TheSameThingInCPP CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(COVERAGE "Build with gcov instrumentation" OFF)

add_library(svc
  src/url_creation.cpp
  src/json.cpp
  src/register_app.cpp
  src/goto_app.cpp)
target_include_directories(svc PUBLIC include)
target_compile_options(svc PRIVATE -Wall -Wextra)

if(COVERAGE)
  target_compile_options(svc PUBLIC --coverage -O0 -g)
  target_link_libraries(svc PUBLIC --coverage)
endif()

enable_testing()
add_executable(unit_tests
  tests/test_main.cpp
  tests/test_url_creation.cpp
  tests/test_json.cpp
  tests/test_register_app.cpp
  tests/test_goto_app.cpp)
target_link_libraries(unit_tests PRIVATE svc)
add_test(NAME unit_tests COMMAND unit_tests)
