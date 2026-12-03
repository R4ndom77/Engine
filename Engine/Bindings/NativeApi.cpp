#include "NativeApi.h"

#include <span>

#include "Engine/Global.h"

namespace {

bool IsLogLevelValid(Engine::Log::Level level) {
    switch (level) {
        case Engine::Log::Level::Trace:
        case Engine::Log::Level::Debug:
        case Engine::Log::Level::Info:
        case Engine::Log::Level::Warn:
        case Engine::Log::Level::Error:
        case Engine::Log::Level::Critical:
            return true;
    }
    return false;
}

void Log(Engine::Log::Level level, const char* message) {
    if (message == nullptr) return;
    if (!IsLogLevelValid(level)) return;
    Engine::Log::ClientLog(level, "{}", message);
}

Engine::MeshHandle CreateMesh(const Engine::Vertex* vertices, uint32_t vertexCount, const uint32_t* indices, uint32_t indexCount) {
    if (vertices == nullptr || vertexCount == 0 || indices == nullptr || vertexCount == 0) {
        ENGINE_ERROR("Empty vertex or index data!");
        return {};
    }
    if (indexCount % 3 != 0) {
        ENGINE_ERROR("Index count is not a multiple of 3! IndexCount: {}", indexCount);
        return {};
    }
    return Engine::Global::s_Renderer->CreateMesh({vertices, vertexCount}, {indices, indexCount});
}

void DestroyMesh(Engine::MeshHandle handle) {
    if (!Engine::Global::s_Renderer->IsValid(handle)) {
        ENGINE_ERROR("MeshHandle is not valid!");
        return;
    }
    Engine::Global::s_Renderer->DestroyMesh(handle);
}

void DrawMesh(Engine::MeshHandle handle) {
    if (!Engine::Global::s_Renderer->IsValid(handle)) {
        ENGINE_ERROR("MeshHandle is not valid!");
        return;
    }
    Engine::Global::s_Renderer->DrawMesh(handle);
}

}

Binding::NativeApi Binding::CreateNativeApi() {
    return NativeApi{ .Log = &Log , .CreateMesh = &CreateMesh, .DestroyMesh = &DestroyMesh, .DrawMesh = &DrawMesh };
}
