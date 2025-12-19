#include "GLFWWindowImpl.h"
#include "Event.h"
#include "WindowEvent.h"
#include "MouseEvent.h"
#include "KeyEvent.h"
#include <stdexcept>
#include <iostream>

GLFWWindowImpl::GLFWWindowImpl(const WindowData& windowData) {
    if (!glfwInit()) {
        throw std::runtime_error("Не удалось инициализировать GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_eventCallback.width = windowData.width;
    m_eventCallback.height = windowData.height;

    m_window = glfwCreateWindow(windowData.width, windowData.height,
        windowData.name.c_str(), nullptr, nullptr);
    if (!m_window) {
        glfwTerminate();
        throw std::runtime_error("Не удалось создать окно GLFW");
    }

    glfwSetWindowUserPointer(m_window, &m_eventCallback);
    glfwMakeContextCurrent(m_window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        throw std::runtime_error("Не удалось загрузить GLAD");
    }

    // Устанавливаем начальный viewport
    int fbWidth, fbHeight;
    glfwGetFramebufferSize(m_window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    // Callback на изменение размеров окна
    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        eventCallback.width = width;
        eventCallback.height = height;
        Event::WindowResizeEvent event(width, height);
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });

    setVSync(true);

    // --- Коллбеки событий ---
    glfwSetWindowCloseCallback(m_window, [](GLFWwindow* window) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        Event::WindowCloseEvent event;
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });

    glfwSetWindowSizeCallback(m_window, [](GLFWwindow* window, int width, int height) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        eventCallback.width = width;
        eventCallback.height = height;
        Event::WindowResizeEvent event(width, height);
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });

    glfwSetCursorPosCallback(m_window, [](GLFWwindow* window, double xPos, double yPos) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        Event::MouseMovedEvent event((float)xPos, (float)yPos);
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });

    glfwSetScrollCallback(m_window, [](GLFWwindow* window, double xOffset, double yOffset) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        Event::MouseScrolledEvent event((float)xOffset, (float)yOffset);
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });

    glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        if (action == GLFW_PRESS) {
            Event::MouseButtonPressedEvent event(button);
            if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        }
        else if (action == GLFW_RELEASE) {
            Event::MouseButtonReleasedEvent event(button);
            if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        }
        });

    glfwSetKeyCallback(m_window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        if (action == GLFW_PRESS) {
            Event::KeyPressedEvent event(key, false);
            if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        }
        else if (action == GLFW_RELEASE) {
            Event::KeyReleasedEvent event(key);
            if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        }
        else if (action == GLFW_REPEAT) {
            Event::KeyPressedEvent event(key, true);
            if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        }
        });

    glfwSetCharCallback(m_window, [](GLFWwindow* window, unsigned int keycode) {
        auto& eventCallback = *(WindowEventData*)glfwGetWindowUserPointer(window);
        Event::KeyTypedEvent event(keycode);
        if (eventCallback.eventCallbackFn) eventCallback.eventCallbackFn(event);
        });
}

GLFWWindowImpl::~GLFWWindowImpl() {
    shutDown();
}

void GLFWWindowImpl::update() {
    glfwSwapBuffers(m_window);
    glfwPollEvents();
}

int GLFWWindowImpl::width() const { return m_eventCallback.width; }
int GLFWWindowImpl::height() const { return m_eventCallback.height; }

void GLFWWindowImpl::setEventCallback(const EventCallbackFn& eventCallbackFn) {
    m_eventCallback.eventCallbackFn = eventCallbackFn;
}

void GLFWWindowImpl::setVSync(bool isEnabled) {
    m_isVSyncEnabled = isEnabled;
    glfwSwapInterval(m_isVSyncEnabled ? 1 : 0);
}

bool GLFWWindowImpl::isVSync() const { return m_isVSyncEnabled; }

void GLFWWindowImpl::shutDown() {
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();
}
