#pragma once

#include <format>
#include <string_view>
#include <utility>
#include <cstdint>

#include "Engine/Export.h"

namespace Engine {

class Log {
public:
    enum class Level : int32_t { Trace = 0, Debug = 1, Info = 2, Warn = 3, Error = 4, Critical = 5 };

    ENGINE_EXPORT static void Init();
    ENGINE_EXPORT static void Shutdown();
private:
    ENGINE_EXPORT static void EngineWrite(Level level, std::string_view message);
    ENGINE_EXPORT static void RuntimeWrite(Level level, std::string_view message);
    ENGINE_EXPORT static void ClientWrite(Level level, std::string_view message);

public:
    template <typename... Args>
    static void EngineLog(Level level, std::format_string<Args...> fmt, Args&&... args) {
        EngineWrite(level, std::format(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    static void RuntimeLog(Level level, std::format_string<Args...> fmt, Args&&... args) {
        RuntimeWrite(level, std::format(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    static void ClientLog(Level level, std::format_string<Args...> fmt, Args&&... args) {
        ClientWrite(level, std::format(fmt, std::forward<Args>(args)...));
    }
};

}

#define ENGINE_LOG_LEVEL_TRACE    0
#define ENGINE_LOG_LEVEL_DEBUG    1
#define ENGINE_LOG_LEVEL_INFO     2
#define ENGINE_LOG_LEVEL_WARN     3
#define ENGINE_LOG_LEVEL_ERROR    4
#define ENGINE_LOG_LEVEL_CRITICAL 5

// Can be overridden from CMake, e.g. ENGINE_LOG_LEVEL=ENGINE_LOG_LEVEL_DEBUG.
#ifndef ENGINE_LOG_LEVEL
    #ifdef NDEBUG
        #define ENGINE_LOG_LEVEL ENGINE_LOG_LEVEL_INFO
    #else
        #define ENGINE_LOG_LEVEL ENGINE_LOG_LEVEL_TRACE
    #endif
#endif

#if ENGINE_LOG_LEVEL <= ENGINE_LOG_LEVEL_TRACE
    #define ENGINE_TRACE(...)  ::Engine::Log::EngineLog(::Engine::Log::Level::Trace, __VA_ARGS__)
    #define RUNTIME_TRACE(...) ::Engine::Log::RuntimeLog(::Engine::Log::Level::Trace, __VA_ARGS__)
    #define CLIENT_TRACE(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Trace, __VA_ARGS__)
#else
    #define ENGINE_TRACE(...)  ((void)0)
    #define RUNTIME_TRACE(...) ((void)0)
    #define CLIENT_TRACE(...) ((void)0)
#endif

#if ENGINE_LOG_LEVEL <= ENGINE_LOG_LEVEL_DEBUG
    #define ENGINE_DEBUG(...)  ::Engine::Log::EngineLog(::Engine::Log::Level::Debug, __VA_ARGS__)
    #define RUNTIME_DEBUG(...) ::Engine::Log::RuntimeLog(::Engine::Log::Level::Debug, __VA_ARGS__)
    #define CLIENT_DEBUG(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Debug, __VA_ARGS__)
#else
    #define ENGINE_DEBUG(...)  ((void)0)
    #define RUNTIME_DEBUG(...) ((void)0)
    #define CLIENT_DEBUG(...) ((void)0)
#endif

#if ENGINE_LOG_LEVEL <= ENGINE_LOG_LEVEL_INFO
    #define ENGINE_INFO(...)   ::Engine::Log::EngineLog(::Engine::Log::Level::Info, __VA_ARGS__)
    #define RUNTIME_INFO(...)  ::Engine::Log::RuntimeLog(::Engine::Log::Level::Info, __VA_ARGS__)
    #define CLIENT_INFO(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Info, __VA_ARGS__)
#else
    #define ENGINE_INFO(...)   ((void)0)
    #define RUNTIME_INFO(...)  ((void)0)
    #define CLIENT_INFO(...) ((void)0)
#endif

#if ENGINE_LOG_LEVEL <= ENGINE_LOG_LEVEL_WARN
    #define ENGINE_WARN(...)   ::Engine::Log::EngineLog(::Engine::Log::Level::Warn, __VA_ARGS__)
    #define RUNTIME_WARN(...)  ::Engine::Log::RuntimeLog(::Engine::Log::Level::Warn, __VA_ARGS__)
    #define CLIENT_WARN(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Warn, __VA_ARGS__)
#else
    #define ENGINE_WARN(...)   ((void)0)
    #define RUNTIME_WARN(...)  ((void)0)
    #define CLIENT_WARN(...) ((void)0)
#endif

#define ENGINE_ERROR(...)     ::Engine::Log::EngineLog(::Engine::Log::Level::Error, __VA_ARGS__)
#define ENGINE_CRITICAL(...)  ::Engine::Log::EngineLog(::Engine::Log::Level::Critical, __VA_ARGS__)
#define RUNTIME_ERROR(...)    ::Engine::Log::RuntimeLog(::Engine::Log::Level::Error, __VA_ARGS__)
#define RUNTIME_CRITICAL(...) ::Engine::Log::RuntimeLog(::Engine::Log::Level::Critical, __VA_ARGS__)
#define CLIENT_ERROR(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Error, __VA_ARGS__)
#define CLIENT_CRITICAL(...) ::Engine::Log::ClientLog(::Engine::Log::Level::Critical, __VA_ARGS__)


