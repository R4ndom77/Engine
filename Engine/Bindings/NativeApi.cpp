#include "NativeApi.h"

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

}

Binding::NativeApi Binding::CreateNativeApi() {
    return NativeApi{ .Log = &Log };
}
