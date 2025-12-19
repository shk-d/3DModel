#pragma once

#include <string>
#include <functional>
#include <glad/glad.h>       // обязательно первым
#include <GLFW/glfw3.h>
#include "Event.h"           // базовый класс событий

namespace Event {
    class Event;
}

class GLFWWindowImpl {
public:
    using EventCallbackFn = std::function<void(Event::Event&)>;

    struct WindowData {
        WindowData(const std::string& windowName, int windowWidth, int windowHeight)
            : name(windowName), width(windowWidth), height(windowHeight) {
        }
        std::string name;
        int width;
        int height;
    };

public:
    GLFWWindowImpl() = delete;
    GLFWWindowImpl(const WindowData& windowData);
    virtual ~GLFWWindowImpl();

    void update();

    int width() const;
    int height() const;

    void setEventCallback(const EventCallbackFn& eventCallbackFn);
    void setVSync(bool isEnabled);
    bool isVSync() const;

    void* nativeWindow() const { return m_window; }

private:
    GLFWwindow* m_window = nullptr;
    bool m_isVSyncEnabled = false;

    struct WindowEventData {
        int width = 0;
        int height = 0;
        EventCallbackFn eventCallbackFn;
    } m_eventCallback;

    void shutDown();
};
