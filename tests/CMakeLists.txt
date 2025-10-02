cmake_minimum_required(VERSION 3.16)

# Find GTest
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    message(STATUS "GTest not found, tests will not be built")
    message(STATUS "To enable tests, install GTest or use FetchContent")
    return()
endif()

include(GoogleTest)

# Test executable
add_executable(ring_buffer_test
    test_ringbuffer.cpp
)

target_include_directories(ring_buffer_test PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(ring_buffer_test PRIVATE
    GTest::GTest
    GTest::Main
)

# Register tests
gtest_discover_tests(ring_buffer_test)

