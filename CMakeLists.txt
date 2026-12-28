cmake_minimum_required(VERSION 3.16)
project(List LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(List main.cpp List.hpp Task3.hpp)

add_subdirectory(external/googletest)

add_executable(ListTests tests/ListTests.cpp List.hpp Task3.hpp)
target_include_directories(ListTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ListTests PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_add_tests(TARGET ListTests)