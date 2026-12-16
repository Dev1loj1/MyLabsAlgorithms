cmake_minimum_required(VERSION 3.16)
project(MultyStackPolin LANGUAGES CXX)

add_executable(MultyStackPolin main.cpp)
set_target_properties(MultyStackPolin PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest 1.14 QUIET CONFIG)
    if(NOT GTest_FOUND)
        include(FetchContent)
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime")
        FetchContent_Declare(
            googletest
            URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
            URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(MultyStackPolinTests tests/multistack_test.cpp)
    target_compile_features(MultyStackPolinTests PRIVATE cxx_std_17)
    target_include_directories(MultyStackPolinTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(MultyStackPolinTests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(MultyStackPolinTests)
endif()
