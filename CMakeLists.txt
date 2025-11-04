cmake_minimum_required(VERSION 3.14)
project(MyVector)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Add test executable
add_executable(my_tests
    tests/test_myvector.cpp
    tests/test_myvector_advanced.cpp
)

# Link GoogleTest
target_link_libraries(my_tests gtest_main)

# Include headers
target_include_directories(my_tests PRIVATE src)

# Discover and register tests
include(GoogleTest)
gtest_discover_tests(my_tests)
