#pragma once
#include "Event.h"

namespace Event {

    using KeyCode = uint16_t;

    class KeyEvent : public Event {
    public:
        KeyCode getKeyCode() const { return m_KeyCode; }
    protected:
        KeyEvent(const KeyCode keycode) : m_KeyCode(keycode) {}
        KeyCode m_KeyCode;
    };

    class KeyPressedEvent : public KeyEvent {
    public:
        KeyPressedEvent(const KeyCode keycode, bool isRepeat = false)
            : KeyEvent(keycode), m_IsRepeat(isRepeat) {
        }

        bool isRepeat() const { return m_IsRepeat; }
        EventType eventType() const override { return EventType::KeyPressed; }
        const char* name() const override { return "KeyPressedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_KeyCode) +
                " (repeat = " + (m_IsRepeat ? "true" : "false") + ")";
        }
    private:
        bool m_IsRepeat;
    };

    class KeyReleasedEvent : public KeyEvent {
    public:
        KeyReleasedEvent(const KeyCode keycode) : KeyEvent(keycode) {}
        EventType eventType() const override { return EventType::KeyReleased; }
        const char* name() const override { return "KeyReleasedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_KeyCode);
        }
    };

    class KeyTypedEvent : public KeyEvent {
    public:
        KeyTypedEvent(const KeyCode keycode) : KeyEvent(keycode) {}
        EventType eventType() const override { return EventType::KeyTyped; }
        const char* name() const override { return "KeyTypedEvent"; }
        std::string toString() const override {
            return std::string(name()) + ": " + std::to_string(m_KeyCode);
        }
    };

}
