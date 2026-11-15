#pragma once

#include <string>

namespace Engine {

enum EventType
{
    KeyPressed,
    KeyRepeated,
    KeyReleased,
    MouseButtonPressed,
    MouseButtonReleased,
    MouseMove,
    MouseScroll,
    WindowResize,
    WindowClose
};

enum EventCategory
{
    KeyEvent,
    MouseButtonEvent,
    MouseScrollEvent,
    MouseMoveEvent,
    WindowEvent
};

class Event
{
public:
    virtual EventType getEventType() = 0;
    virtual EventCategory getEventCategory() = 0;

    virtual std::string getName() = 0;

    virtual std::string toString() = 0;
};

}
