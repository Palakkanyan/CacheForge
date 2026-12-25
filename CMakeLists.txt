cmake_minimum_required(VERSION 3.16)

project(CacheForge LANGUAGES CXX)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

add_compile_options(-Wall -Wextra -Wpedantic)

option(ENABLE_SANITIZERS "Enable Address Sanitizer" ON)

if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_library(cache_engine
    src/lru_cache.cpp
)

target_include_directories(cache_engine PUBLIC include)

add_executable(cache_test
    tests/lru_cache_test.cpp
)

target_link_libraries(cache_test
    PRIVATE
    cache_engine
    GTest::gtest_main
)

enable_testing()
add_test(NAME CacheTest COMMAND cache_test)
