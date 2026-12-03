#pragma once

#include <memory>

#include "Renderer.h"

namespace Engine {

class Global {
public:
    inline static Renderer* s_Renderer;
};

}
