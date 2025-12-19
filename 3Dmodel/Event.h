#pragma once
#include <string>

namespace Event {

    enum class EventType {
        None = 0,
        WindowClose, WindowResize,
        KeyPressed, KeyReleased, KeyTyped,
        MouseButtonPressed, MouseButtonReleased,
        MouseMoved, MouseScrolled
    };

    class Event {
    public:
        virtual ~Event() = default;
        virtual EventType eventType() const = 0;
        virtual std::string toString() const = 0;
        virtual const char* name() const = 0;   // имя события
    };

}
