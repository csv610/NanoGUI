cmake_minimum_required(VERSION 3.15)
project(nanogui_tests)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest QUIET)

if(NOT GTest_FOUND)
    message(STATUS "GTest not found, using FetchContent to download it")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${NANOGUI_EIGEN_INCLUDE_DIR}
)

add_executable(nanogui_tests
    test_main.cpp
)

target_link_libraries(nanogui_tests
    GTest::gtest
    GTest::gtest_main
    nanogui
    glfw
)

include(GoogleTest)
gtest_discover_tests(nanogui_tests)