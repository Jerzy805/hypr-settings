cmake_minimum_required(VERSION 3.20)
project(hypr-settings LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # dla clangd

option(HS_BUILD_TESTS "Build tests" ON)

# Wspólne ostrzeżenia, linkujemy je do każdego targetu, który ma je dostać
add_library(hs_warnings INTERFACE)
target_compile_options(hs_warnings INTERFACE -Wall -Wextra -Wpedantic)

add_subdirectory(core)
add_subdirectory(cli)

if(HS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()