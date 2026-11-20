#pragma once

#include <cstdint>
#include <string>
#include <memory>

namespace Engine {

struct WindowAttributes {
    int Width, Height;
    std::string Title;
};

class Window {
public:
    struct FrameBufferSize {
        uint32_t Width, Height;
    };

    virtual ~Window() = default;

    virtual FrameBufferSize GetFramebufferSize() = 0;
    virtual bool ShouldClose() = 0;

    virtual void* GetHandle() const = 0;
    [[nodiscard]] static std::unique_ptr<Window> Create(const WindowAttributes& attributes);
};

}
