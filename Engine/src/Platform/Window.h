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

    [[nodiscard]] virtual FrameBufferSize GetFramebufferSize() const = 0;
    [[nodiscard]] virtual bool ShouldClose() const = 0;
    virtual void PollEvents() = 0;
    virtual void WaitEvents() = 0;

    virtual void* GetHandle() const = 0;
    [[nodiscard]] static std::unique_ptr<Window> Create(const WindowAttributes& attributes);
};

}
