# Engine
[![Build](https://github.com/R4ndom77/Engine/actions/workflows/build.yml/badge.svg)](https://github.com/R4ndom77/Engine/actions/workflows/build.yml)

Small hobby game engine project made in C++ with Vulkan as the graphics API. Scripting will be done in C#. Still in very early development. The engine can only render simple shapes like rectangles and scripting is in development. Currently only Linux is supported (tested on Wayland) Windows support will come eventually.

## Usage
The following example will draw a square that changes into a triangle and back every 10000 frames. Note that currently only C# game code in Sandbox works as it's hardcoded into Engine.cpp. This will change at some point.

Example usage of the Engine:
```csharp

using System.Numerics;
using Engine;
using Engine.Renderer;

namespace Sandbox;

public class SandboxGame : Game
{
    private static readonly Vertex[] SquareVertices =
    [
        new(new Vector2(-0.5f, -0.5f), new Vector3(1.0f, 0.0f, 0.0f)),
        new(new Vector2( 0.5f, -0.5f), new Vector3(0.0f, 1.0f, 0.0f)),
        new(new Vector2( 0.5f,  0.5f), new Vector3(0.0f, 0.0f, 1.0f)),
        new(new Vector2(-0.5f,  0.5f), new Vector3(1.0f, 1.0f, 1.0f)),
    ];

    private static readonly Vertex[] TriangleVertices =
    [
        new(new Vector2( 0.0f, -0.5f), new Vector3(1.0f, 0.0f, 0.0f)),
        new(new Vector2( 0.5f,  0.5f), new Vector3(0.0f, 1.0f, 0.0f)),
        new(new Vector2(-0.5f,  0.5f), new Vector3(0.0f, 0.0f, 1.0f)),
    ];

    private static readonly uint[] SquareIndices = [0, 1, 2, 2, 3, 0];

    private static readonly uint[] TriangleIndices = [0, 1, 2];
    
    private Mesh? _square;
    private Mesh? _triangle;
    private int _count = 0;
    private bool _isSquare = true;
    
    public override void Init()
    {
        Log.Info("Hello!");
        
        _square = new Mesh(SquareVertices, SquareIndices);
        _triangle = new Mesh(TriangleVertices, TriangleIndices);
    }

    public override void Update(float deltaTime)
    {
        if (_square == null || _triangle == null)
        {
            Log.Error("Square or Triangle is null!");
            return;
        }
        
        if (_count == 10000)
        {
            _count = 0;
            _isSquare = !_isSquare;
        }
        _count++;

        Renderer.DrawMesh(_isSquare ? _square : _triangle);
    }
}

```

Screenshot of a square renderer with the engine:
![Screenshot from engine](images/square.png)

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
