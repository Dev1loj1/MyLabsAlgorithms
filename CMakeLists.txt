cmake_minimum_required(VERSION 3.20...3.24)
project(StackOnListPolin LANGUAGES CXX)

include(CTest)

if(BUILD_TESTING)
  find_package(GTest QUIET)
  if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    FetchContent_MakeAvailable(googletest)
  endif()

  add_executable(StackOnListPolin
    tests/stack_test.cpp
    tests/list_test.cpp
  )
  target_compile_features(StackOnListPolin PRIVATE cxx_std_20)
  target_include_directories(StackOnListPolin PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(StackOnListPolin PRIVATE GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(StackOnListPolin)
endif()
