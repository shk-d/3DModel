#include "Camera3D.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera3D::Camera3D(float fovY, float aspectRatio, float nearPlane, float farPlane)
    : m_fovY(fovY), m_aspectRatio(aspectRatio), m_nearPlane(nearPlane), m_farPlane(farPlane)
{
    setRotation({ 0.0f, -90.0f, 0.0f }); // yaw = -90, pitch = 0
    m_projectionMatrix = glm::perspective(glm::radians(m_fovY), m_aspectRatio, m_nearPlane, m_farPlane);
}

void Camera3D::updateProjection(int width, int height) {
    if (height == 0) height = 1;
    m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    m_projectionMatrix = glm::perspective(glm::radians(m_fovY), m_aspectRatio, m_nearPlane, m_farPlane);
}

const glm::mat4& Camera3D::projectionMatrix() const {
    return m_projectionMatrix;
}

glm::mat4 Camera3D::viewMatrix() const {
    const glm::vec3 pos = position();
    return glm::lookAt(pos, pos + front(), up());
}

glm::vec3 Camera3D::front() const {
    glm::vec3 rot = rotation();
    float pitch = rot.x;
    float yaw = rot.y;

    glm::vec3 f;
    f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.y = sin(glm::radians(pitch));
    f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    return glm::normalize(f);
}

glm::vec3 Camera3D::right() const {
    return glm::normalize(glm::cross(front(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::vec3 Camera3D::up() const {
    return glm::normalize(glm::cross(right(), front()));
}

void Camera3D::moveForward(float step) {
    setPosition(position() + front() * step);
}

void Camera3D::moveRight(float step) {
    setPosition(position() + right() * step);
}

void Camera3D::moveUp(float step) {
    setPosition(position() + glm::vec3(0.0f, 1.0f, 0.0f) * step);
}

void Camera3D::rotate(float yawOffset, float pitchOffset) {
    glm::vec3 rot = rotation();
    rot.x += pitchOffset; // pitch
    rot.y += yawOffset;   // yaw

    if (rot.x > 89.0f) rot.x = 89.0f;
    if (rot.x < -89.0f) rot.x = -89.0f;

    setRotation(rot);
}
