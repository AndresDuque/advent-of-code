cmake_minimum_required(VERSION 3.30)
message(STATUS "Testing advent of code 2026")

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
find_package(GTest REQUIRED)

add_executable(advent_code_26_test main.cpp)
target_link_libraries(advent_code_26_test PRIVATE advent_code_26 GTest::gtest_main) 

configure_file(
    "${PROJECT_SOURCE_DIR}/data/day1.txt"
    "${CMAKE_CURRENT_BINARY_DIR}/data/day1.txt"
    COPYONLY
)

target_compile_definitions(advent_code_26_test PRIVATE
    ADVENT_DATA_FILE="${CMAKE_CURRENT_BINARY_DIR}/data/day1.txt"
)

include(GoogleTest)
gtest_discover_tests(advent_code_26_test)

