#pragma once

#include "Engine/Log.h"

namespace Binding {

struct NativeApi {
    void (*Log)(Engine::Log::Level level, const char* message);
};

NativeApi CreateNativeApi();

}
