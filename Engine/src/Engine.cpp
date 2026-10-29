#include "Engine/Engine.h"

#include <iostream>
#include <ostream>
#include <Math/Vector.h>

namespace Engine {

int Run() {
    std::cout << "Engine running!" << std::endl;

    Math::Vec2 Vector{1.0f, 2.0f};
    std::cout << Vector.y << std::endl;

    return 0;
}

}
