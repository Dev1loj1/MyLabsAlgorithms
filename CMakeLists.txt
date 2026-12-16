cmake_minimum_required(VERSION 4.3)
project(DlistPolin)

set(CMAKE_CXX_STANDARD 20)

add_executable(DlistPolin main.cpp)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(DlistPolinTests tests.cpp)
    target_link_libraries(DlistPolinTests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(DlistPolinTests)
endif()
