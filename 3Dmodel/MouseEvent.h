#pragma once
#include "Event.h"
#include <glm/glm.hpp>

namespace Event {

    using MouseCode = uint16_t;

    class MouseMovedEvent : public Event {
    public:
        MouseMovedEvent(float x, float y) : m_mouseX(x), m_mouseY(y) {}
        float X() const { return m_mouseX; }
        float Y() const { return m_mouseY; }
        glm::vec2 position() const { return { m_mouseX, m_mouseY }; } // удобный метод
        EventType eventType() const override { return EventType::MouseMoved; }
        const char* name() const override { return "MouseMovedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_mouseX) + ", " + std::to_string(m_mouseY);
        }
    private:
        float m_mouseX, m_mouseY;
    };

    class MouseScrolledEvent : public Event {
    public:
        MouseScrolledEvent(float xOffset, float yOffset)
            : m_xOffset(xOffset), m_yOffset(yOffset) {
        }
        float offsetX() const { return m_xOffset; }
        float offsetY() const { return m_yOffset; }
        EventType eventType() const override { return EventType::MouseScrolled; }
        const char* name() const override { return "MouseScrolledEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_xOffset) + ", " + std::to_string(m_yOffset);
        }
    private:
        float m_xOffset, m_yOffset;
    };

    class MouseButtonEvent : public Event {
    public:
        MouseButtonEvent(MouseCode button) : m_button(button) {}
        MouseCode getMouseButton() const { return m_button; }
    protected:
        MouseCode m_button;
    };

    class MouseButtonPressedEvent : public MouseButtonEvent {
    public:
        MouseButtonPressedEvent(MouseCode button) : MouseButtonEvent(button) {}
        EventType eventType() const override { return EventType::MouseButtonPressed; }
        const char* name() const override { return "MouseButtonPressedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_button);
        }
    };

    class MouseButtonReleasedEvent : public MouseButtonEvent {
    public:
        MouseButtonReleasedEvent(MouseCode button) : MouseButtonEvent(button) {}
        EventType eventType() const override { return EventType::MouseButtonReleased; }
        const char* name() const override { return "MouseButtonReleasedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_button);
        }
    };

}
