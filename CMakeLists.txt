cmake_minimum_required(VERSION 3.20)
project(listPolin LANGUAGES CXX)

add_library(list INTERFACE)
target_include_directories(list INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(list INTERFACE cxx_std_20)

add_executable(listPolin main.cpp)
target_link_libraries(listPolin PRIVATE list)

include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
  endif()
  set(gtest_force_shared_crt ON CACHE BOOL "Use the shared C runtime for GoogleTest on MSVC")
  FetchContent_Declare(
    googletest
    URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
  )
  FetchContent_MakeAvailable(googletest)

  add_executable(list_tests tests/list_test.cpp)
  target_link_libraries(list_tests PRIVATE list GTest::gtest)
  include(GoogleTest)
  gtest_discover_tests(list_tests)
endif()
