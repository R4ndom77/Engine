#pragma once

#include "Engine/Log.h"
#include "Engine/Mesh.h"

namespace Binding {

struct NativeApi {
    void (*Log)(Engine::Log::Level level, const char* message);

    //Renderer
    Engine::MeshHandle (*CreateMesh)(const Engine::Vertex* vertices, uint32_t vertexCount, const uint32_t* indices, uint32_t indexCount);
    void (*DestroyMesh)(Engine::MeshHandle handle);
    void (*DrawMesh)(Engine::MeshHandle handle);
};

NativeApi CreateNativeApi();

}
