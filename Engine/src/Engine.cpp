#include "Engine/Engine.h"

#include <Math/Vector.h>
#include "spdlog/spdlog.h"

namespace Engine {

int Run() {
    spdlog::info("Engine running!");

    Math::Vec2 Vector{1.0f, 2.0f};
    spdlog::info(Vector.y);

    return 0;
}

}
