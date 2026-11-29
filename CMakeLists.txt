cmake_minimum_required(VERSION 3.22)

project(Engine-float VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


# Add an executable target
add_executable(Engine-float
    src/main.cpp
    include/ecs/core.hpp
    include/ecs/sparse_set.hpp
)

target_include_directories(Engine-float PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(Engine-float PRIVATE SFML::Graphics )

# Required to use std::expected on win32
target_link_libraries(Engine-float PRIVATE stdc++exp)

# Add a testing target
enable_testing()

add_executable(
  tests 
  tests/ecs/sparse_set_tests.cpp
  tests/ecs/query_tests.cpp
)
target_link_libraries(
  tests
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)