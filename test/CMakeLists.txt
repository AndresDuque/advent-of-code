cmake_minimum_required(VERSION 3.30)
message(STATUS "Testing advent of code 2026")

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
find_package(GTest REQUIRED)

add_executable(advent_code_26_test main.cpp)
target_link_libraries(advent_code_26_test PRIVATE advent_code_26 GTest::gtest_main) 

