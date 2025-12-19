#pragma once
#include "Event.h"
#include <glm/glm.hpp>

namespace Event {

    class WindowResizeEvent : public Event {
    public:
        WindowResizeEvent(int width, int height) : m_width(width), m_height(height) {}
        int getWidth() const { return m_width; }
        int getHeight() const { return m_height; }
        glm::ivec2 size() const { return { m_width, m_height }; } // удобный метод
        EventType eventType() const override { return EventType::WindowResize; }
        const char* name() const override { return "WindowResizeEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_width) + ", " + std::to_string(m_height);
        }
    private:
        int m_width, m_height;
    };

    class WindowCloseEvent : public Event {
    public:
        EventType eventType() const override { return EventType::WindowClose; }
        const char* name() const override { return "WindowCloseEvent"; }
        std::string toString() const override { return std::string(name()); }
    };

}
