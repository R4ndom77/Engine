cmake_minimum_required(VERSION 4.3)
project(Engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put all executables and shared libraries in one folder so the runtime
# (and later the .NET host) can find everything next to each other.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(ENGINE_BUILD_TESTS "Build unit tests" ON)

include(cmake/BuildSpeed.cmake)
include(cmake/CompilerWarnings.cmake)

if(ENGINE_BUILD_TESTS)
    enable_testing()
    include(cmake/Dependencies.cmake)
endif()

add_subdirectory(Math)
add_subdirectory(Engine)
add_subdirectory(Runtime)
