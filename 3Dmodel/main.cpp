#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "GLFWWindowImpl.h"
#include "Camera3D.h"
#include "Transform.h"
#include "Shader.h"
#include "KeyEvent.h"
#include "MouseEvent.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <vector>

static float cubeVertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f
};

static unsigned int cubeIndices[] = {
    0, 1, 2, 2, 3, 0,
    4, 5, 6, 6, 7, 4,
    8, 9,10,10,11, 8,
   12,13,14,14,15,12,
   16,17,18,18,19,16,
   20,21,22,22,23,20
};

int main() {
    setlocale(LC_ALL, "");

    GLFWWindowImpl window({ "Lab3D", 800, 600 });

    Camera3D camera(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);
    camera.setPosition({ 0.0f, 0.0f, 3.0f });
    camera.setRotation({ 0.0f, -90.0f, 0.0f });

    std::vector<Transform> models;
    models.emplace_back();
    models.back().setPosition({ -1.5f, 0.0f, 0.0f });
    models.emplace_back();
    models.back().setPosition({ 1.5f, 0.0f, 0.0f });

    int selectedIndex = 0;
    float lastX = 400.0f, lastY = 300.0f;
    bool firstMouse = true;
    bool rotateCube = false;
    float cubeYaw = 0.0f, cubePitch = 0.0f;

    window.setEventCallback([&](Event::Event& e) {
        if (e.eventType() == Event::EventType::KeyPressed) {
            auto& key = static_cast<Event::KeyPressedEvent&>(e);
            float step = 0.1f;

            if (key.getKeyCode() == GLFW_KEY_TAB) {
                selectedIndex = (selectedIndex + 1) % (models.size() + 1);
                std::cout << "Selected: " << selectedIndex << std::endl;
            }

            if (selectedIndex == 0) {
                if (key.getKeyCode() == GLFW_KEY_W) camera.moveForward(step);
                if (key.getKeyCode() == GLFW_KEY_S) camera.moveForward(-step);
                if (key.getKeyCode() == GLFW_KEY_A) camera.moveRight(-step);
                if (key.getKeyCode() == GLFW_KEY_D) camera.moveRight(step);
            }
            else {
                Transform& obj = models[selectedIndex - 1];
                if (key.getKeyCode() == GLFW_KEY_W) obj.translate({ 0.0f, 0.0f, -step });
                if (key.getKeyCode() == GLFW_KEY_S) obj.translate({ 0.0f, 0.0f,  step });
                if (key.getKeyCode() == GLFW_KEY_A) obj.translate({ -step, 0.0f, 0.0f });
                if (key.getKeyCode() == GLFW_KEY_D) obj.translate({ step, 0.0f, 0.0f });
            }
        }

        if (e.eventType() == Event::EventType::MouseButtonPressed) {
            auto& btn = static_cast<Event::MouseButtonPressedEvent&>(e);
            if (btn.getMouseButton() == GLFW_MOUSE_BUTTON_RIGHT && selectedIndex > 0) {
                rotateCube = true;
            }
        }

        if (e.eventType() == Event::EventType::MouseButtonReleased) {
            auto& btn = static_cast<Event::MouseButtonReleasedEvent&>(e);
            if (btn.getMouseButton() == GLFW_MOUSE_BUTTON_RIGHT) {
                rotateCube = false;
            }
        }

        if (e.eventType() == Event::EventType::MouseMoved) {
            auto& mouse = static_cast<Event::MouseMovedEvent&>(e);
            float xpos = mouse.X();
            float ypos = mouse.Y();

            if (firstMouse) {
                lastX = xpos;
                lastY = ypos;
                firstMouse = false;
            }

            float xoffset = xpos - lastX;
            float yoffset = ypos - lastY;

            lastX = xpos;
            lastY = ypos;

            if (selectedIndex == 0) {
                camera.rotate(xoffset * 0.1f, yoffset * 0.1f);
            }
            else if (rotateCube) {
                cubeYaw += xoffset * 0.5f;
                cubePitch += yoffset * 0.5f;
                models[selectedIndex - 1].setRotation({ cubePitch, cubeYaw, 0.0f });
            }
        }
        });

    glEnable(GL_DEPTH_TEST);

    Shader shader("vertex_shader.glsl", "fragment_shader.glsl");
    if (!shader.isCompiled()) {
        std::cerr << "[Ошибка] Шейдер не скомпилирован!" << std::endl;
        return -1;
    }

    unsigned int VAO = 0, VBO = 0, EBO = 0;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    while (!glfwWindowShouldClose((GLFWwindow*)window.nativeWindow())) {
        glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setVec3("u_lightColor", 1.0f, 1.0f, 1.0f);
        shader.setVec3("u_lightDirection", -0.2f, -1.0f, -0.3f);
        shader.setVec3("u_viewPos", camera.position().x, camera.position().y, camera.position().z);

        glm::mat4 view = camera.viewMatrix();
        glm::mat4 proj = camera.projectionMatrix();

        glBindVertexArray(VAO);

        {
            glm::mat4 model = models[0].transformMatrix();
            shader.setMat4("u_model", &model[0][0]);
            shader.setMat4("u_view", &view[0][0]);
            shader.setMat4("u_projection", &proj[0][0]);
            shader.setVec3("u_baseColor", 0.85f, 0.2f, 0.2f);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        {
            glm::mat4 model = models[1].transformMatrix();
            shader.setMat4("u_model", &model[0][0]);
            shader.setMat4("u_view", &view[0][0]);
            shader.setMat4("u_projection", &proj[0][0]);
            shader.setVec3("u_baseColor", 0.2f, 0.8f, 0.25f);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        if (selectedIndex > 0) {
            int idx = selectedIndex - 1;
            glm::mat4 model = models[idx].transformMatrix();
            shader.setMat4("u_model", &model[0][0]);
            shader.setMat4("u_view", &view[0][0]);
            shader.setMat4("u_projection", &proj[0][0]);
            shader.setVec3("u_baseColor", 1.0f, 1.0f, 0.0f);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }

        window.update();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    return 0;
}
