# Engine
[![Build](https://github.com/R4ndom77/Engine/actions/workflows/build.yml/badge.svg)](https://github.com/R4ndom77/Engine/actions/workflows/build.yml)

Small hobby game engine project made in C++ with Vulkan as the graphics API. Scripting will be done in C#. Still in very early development. The engine can only render simple shapes like rectangles and scripting is in development. Currently only Linux is supported (tested on Wayland) Windows support will come eventually.

![Screenshot from engine](images/square.png)
Screenshot of a square renderer with the engine

## Building

### Linux
**Required software:**
* CMake >= 3.24
* C++23 compiler
* Vulkan headers >= 1.4.363 + loader
* slangc (for compiling shaders)
* .NET 10 SDK
* git
* GPU driver with Vulkan support

The project also uses GLFW, spdlog and Catch2 libraries. These should download automatically.

If GLFW 3.4 isn't installed, it is built from source and needs the development packages for:
* pkg-config
* Wayland and xkbcommon
* X11 (Xrandr, Xinerama, Xcursor, Xi)

**Building:**
* Clone the project
* cd Engine
* cmake -B build -DCMAKE_BUILD_TYPE=Release
* cmake --build build
* ./build/bin/Runtime

The C# projects are built automatically with the CMake build
