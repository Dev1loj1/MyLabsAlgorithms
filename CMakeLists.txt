cmake_minimum_required(VERSION 3.16)
project(sets_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(BitField STATIC src/BitField.cpp)
target_include_directories(BitField PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(Set STATIC src/Set.cpp)
target_include_directories(Set PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(Set PUBLIC BitField)

add_executable(sieve main.cpp)
target_link_libraries(sieve PRIVATE Set)

include(CTest)
if(BUILD_TESTING)
    add_executable(bitfield_tests tests/BitFieldTests.cpp)
    target_link_libraries(bitfield_tests PRIVATE BitField)
    add_test(NAME BitFieldTests COMMAND bitfield_tests)

    add_executable(set_tests tests/SetTests.cpp)
    target_link_libraries(set_tests PRIVATE Set)
    add_test(NAME SetTests COMMAND set_tests)
endif()
