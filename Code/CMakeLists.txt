cmake_minimum_required(VERSION 3.10)
project(TestCau2)

set(CMAKE_CXX_STANDARD 17)

# Thêm file test
add_executable(test_cases_cau2 test_cases_cau2.cpp)

# Thêm gtest
find_package(GTest CONFIG REQUIRED)
target_link_libraries(test_cases_cau2 PRIVATE GTest::gtest GTest::gtest_main)
