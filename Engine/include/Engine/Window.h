#pragma once

#include <string>

#include "Engine/Export.h"

struct GLFWwindow;

namespace Engine {

class Window {
public:
    ENGINE_EXPORT Window(int width, int height, std::string name);
    ENGINE_EXPORT ~Window();

    GLFWwindow* GetHandle() { return m_Window; }
private:
    GLFWwindow* m_Window = nullptr;
};

}
