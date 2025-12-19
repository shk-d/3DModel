#pragma once
#include "Transform.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera3D : public Transform {
public:
    Camera3D() = default;
    Camera3D(float fovY, float aspectRatio, float nearPlane, float farPlane);
    ~Camera3D() = default;

    // обновить матрицу проекции при изменении размеров окна
    void updateProjection(int width, int height);

    // получить матрицу проекции
    const glm::mat4& projectionMatrix() const;

    // получить матрицу вида (камера смотрит на сцену)
    glm::mat4 viewMatrix() const;

    // движение камеры
    void moveForward(float step);
    void moveRight(float step);
    void moveUp(float step);

    void rotate(float yawOffset, float pitchOffset);

    // направления камеры
    glm::vec3 front() const;
    glm::vec3 right() const;
    glm::vec3 up() const;

private:
    glm::mat4 m_projectionMatrix{ 1.0f };
    float m_fovY = 45.0f;
    float m_aspectRatio = 1.0f;
    float m_nearPlane = 0.1f;
    float m_farPlane = 100.0f;
};
