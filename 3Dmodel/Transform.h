#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Transform {
public:
    Transform();
    ~Transform() = default;

    // Установка параметров
    void setPosition(const glm::vec3& position);
    void setRotation(const glm::vec3& rotation);   // rotation в градусах (x, y, z)
    void setScale(const glm::vec3& scale);

    // Получение параметров
    const glm::vec3& position() const;
    const glm::vec3& rotation() const;
    const glm::vec3& scale() const;

    // Дополнительные методы для управления
    void translate(const glm::vec3& delta);        // сдвиг
    void rotate(const glm::vec3& delta);           // добавить вращение
    void scaleBy(const glm::vec3& factor);         // умножить масштаб

    // Матрица преобразования: Translate * Rotate * Scale
    glm::mat4 transformMatrix() const;

private:
    glm::vec3 m_position;
    glm::vec3 m_rotation;
    glm::vec3 m_scale;
};
