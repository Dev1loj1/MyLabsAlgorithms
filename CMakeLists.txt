cmake_minimum_required(VERSION 3.20)
project(QueueOnListPolin LANGUAGES CXX)

add_library(queue_impl INTERFACE)
target_include_directories(queue_impl INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(queue_impl INTERFACE cxx_std_20)

add_executable(QueueOnListPolin main.cpp)
target_link_libraries(QueueOnListPolin PRIVATE queue_impl)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest 1.14 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime")
        FetchContent_Declare(
            googletest
            URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.16.0
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(QueueTests queue_test.cpp)
    target_link_libraries(QueueTests PRIVATE queue_impl GTest::gtest_main)

    add_test(NAME QueueTests COMMAND QueueTests)
    get_filename_component(COMPILER_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set_tests_properties(QueueTests PROPERTIES
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${COMPILER_BIN_DIR}")
endif()
