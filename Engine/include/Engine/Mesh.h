#pragma once
#include "Handle.h"
#include "Math/Vector.h"

namespace Engine {

struct Vertex {
    Math::Vec2 position;
    Math::Vec3 color;
};

struct MeshTag;
using MeshHandle = Handle<MeshTag>;

}
