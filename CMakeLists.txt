cmake_minimum_required(VERSION 3.16)
project(BitArrayLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src/bit_array)

enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(test_bit_array 
    tests/test_bit_array.cpp
    tests/test_size.cpp
    tests/test_bits.cpp
    tests/test_bitwise.cpp
    tests/test_shifts.cpp
)
target_link_libraries(test_bit_array PRIVATE bit_array GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_bit_array)
