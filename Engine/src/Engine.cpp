#include "Engine/Engine.h"

#include <Math/Vector.h>
#include <Engine/Log.h>

namespace Engine {

int Run() {
    ENGINE_INFO("Starting Engine!");

    Math::Vec2 Vector{1.0f, 2.0f};
    ENGINE_DEBUG("x={}", Vector.x);

    return 0;
}

}
