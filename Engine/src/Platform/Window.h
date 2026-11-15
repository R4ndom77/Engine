#pragma once

#include <string>
#include <memory>

#include <Math/Vector.h>

namespace Engine {

struct WindowAttributes {
    int Width, Height;
    std::string Title;
};

class Window {
public:
    virtual ~Window() = default;

    virtual void GetFramebufferSize(int &width, int &height) = 0;
    virtual bool ShouldClose() = 0;

    virtual void* GetHandle() const = 0;
    [[nodiscard]] static std::unique_ptr<Window> Create(const WindowAttributes& attributes);
};

}
