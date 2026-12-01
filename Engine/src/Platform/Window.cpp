#include "../../include/Engine/Window.h"

#include <Platform/GLFW/DesktopWindow.h>

namespace Engine {

std::unique_ptr<Window> Window::Create(const WindowAttributes &attributes) {
    return std::make_unique<DesktopWindow>(attributes);
}

}
