#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Transform {
public:
    Transform();
    ~Transform() = default;

    void setPosition(const glm::vec3& position);
    void setRotation(const glm::vec3& rotation); 
    void setScale(const glm::vec3& scale);

    const glm::vec3& position() const;
    const glm::vec3& rotation() const;
    const glm::vec3& scale() const;

    void translate(const glm::vec3& delta);     
    void rotate(const glm::vec3& delta);        
    void scaleBy(const glm::vec3& factor);         

    glm::mat4 transformMatrix() const;

private:
    glm::vec3 m_position;
    glm::vec3 m_rotation;
    glm::vec3 m_scale;
};
