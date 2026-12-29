cmake_minimum_required(VERSION 3.14)

project(matrix LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build unit tests with GoogleTest" ON)
option(ENABLE_COVERAGE "Enable code coverage reporting" OFF)

add_library(matrix INTERFACE)
target_include_directories(matrix INTERFACE include template)

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest
        GIT_TAG v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")
    if(NOT TEST_SOURCES)
        message(FATAL_ERROR "No test sources found in ${CMAKE_CURRENT_SOURCE_DIR}/tests")
    endif()

    add_executable(matrix_tests ${TEST_SOURCES})
    target_link_libraries(matrix_tests PRIVATE ${PROJECT_NAME} GTest::gtest_main)

    if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(matrix_tests PRIVATE --coverage -O0 -g)
        target_link_options(matrix_tests PRIVATE --coverage)
    endif()

    include(GoogleTest)
    gtest_discover_tests(matrix_tests)
endif()