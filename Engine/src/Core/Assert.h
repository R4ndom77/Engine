#pragma once

#include <cstdlib>
#include "Engine/Log.h"

#if defined(_MSC_VER)
    #define ENGINE_DEBUGBREAK() __debugbreak()
#elif defined(__clang__)
    #define ENGINE_DEBUGBREAK() __builtin_debugtrap()
#else
    #include <csignal>
    #define ENGINE_DEBUGBREAK() std::raise(SIGTRAP)
#endif

#ifndef ENGINE_ENABLE_ASSERTS
    #ifdef NDEBUG
        #define ENGINE_ENABLE_ASSERTS 0
    #else
        #define ENGINE_ENABLE_ASSERTS 1
    #endif
#endif

#if ENGINE_ENABLE_ASSERTS
    #define ENGINE_ASSERT(cond, ...)                                                   \
        do {                                                                           \
            if (!(cond)) [[unlikely]] {                                                \
                ENGINE_CRITICAL("Assertion failed: {} ({}:{})", #cond, __FILE__, __LINE__); \
                ENGINE_CRITICAL(__VA_ARGS__);                                          \
                ENGINE_DEBUGBREAK();                                                   \
                std::abort();                                                          \
            }                                                                          \
        } while (0)
#else
    #define ENGINE_ASSERT(cond, ...) ((void)sizeof(!(cond)))
#endif
