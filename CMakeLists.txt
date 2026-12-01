# 3.24 is the oldest version with every feature used here (FetchContent's
# FIND_PACKAGE_ARGS). The "...4.3" upper bound enables the newer policies on
# versions up to 4.3, so modern CMake doesn't fall back to 3.24-era behavior.
cmake_minimum_required(VERSION 3.24...4.3)
project(Engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put all executables and shared libraries in one folder so the runtime
# (and later the .NET host) can find everything next to each other.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Everything is compiled as position-independent code, including downloaded
# dependencies. Static libraries such as a FetchContent-built spdlog or GLFW are
# linked into libEngine.so, and code in a shared library must be PIC.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(ENGINE_BUILD_TESTS "Build unit tests" ON)

include(cmake/BuildSpeed.cmake)
include(cmake/CompilerWarnings.cmake)
include(cmake/Dependencies.cmake)
include(cmake/DotNet.cmake)

if(ENGINE_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(Math)
add_subdirectory(Engine)
add_subdirectory(Runtime)

# The C# game the runtime hosts. Building Sandbox also builds ScriptCore,
# because Sandbox references it. Everything lands in bin/ next to Runtime.
engine_add_dotnet_project(ScriptCoreScripts ${CMAKE_SOURCE_DIR}/ScriptCore/ScriptCore.csproj)
engine_add_dotnet_project(SandboxScripts ${CMAKE_SOURCE_DIR}/Games/Sandbox/Sandbox.csproj)
# Sandbox builds ScriptCore too (project reference). Ordering the two targets
# keeps them from building ScriptCore at the same time into the same folder.
add_dependencies(SandboxScripts ScriptCoreScripts)
add_dependencies(Runtime ScriptCoreScripts SandboxScripts)
