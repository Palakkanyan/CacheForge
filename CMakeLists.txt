cmake_minimum_required(VERSION 3.16)

project(CacheForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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
    tests/cache_test.cpp
)

target_link_libraries(cache_test PRIVATE cache_engine)

enable_testing()
add_test(NAME CacheTest COMMAND cache_test)