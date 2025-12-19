#include "Transform.h"

Transform::Transform()
    : m_position(0.0f, 0.0f, 0.0f),
    m_rotation(0.0f, 0.0f, 0.0f),
    m_scale(1.0f, 1.0f, 1.0f) {
}

void Transform::setPosition(const glm::vec3& position) {
    m_position = position;
}

void Transform::setRotation(const glm::vec3& rotation) {
    m_rotation = rotation;
}

void Transform::setScale(const glm::vec3& scale) {
    m_scale = scale;
}

const glm::vec3& Transform::position() const {
    return m_position;
}

const glm::vec3& Transform::rotation() const {
    return m_rotation;
}

const glm::vec3& Transform::scale() const {
    return m_scale;
}

// новые методы
void Transform::translate(const glm::vec3& delta) {
    m_position += delta;
}

void Transform::rotate(const glm::vec3& delta) {
    m_rotation += delta;
}

void Transform::scaleBy(const glm::vec3& factor) {
    m_scale *= factor;
}

glm::mat4 Transform::transformMatrix() const {
    glm::mat4 mat(1.0f);

    // Перенос
    mat = glm::translate(mat, m_position);

    // Повороты (по осям X, Y, Z)
    mat = glm::rotate(mat, glm::radians(m_rotation.x), glm::vec3(1, 0, 0));
    mat = glm::rotate(mat, glm::radians(m_rotation.y), glm::vec3(0, 1, 0));
    mat = glm::rotate(mat, glm::radians(m_rotation.z), glm::vec3(0, 0, 1));

    // Масштаб
    mat = glm::scale(mat, m_scale);

    return mat;
}
