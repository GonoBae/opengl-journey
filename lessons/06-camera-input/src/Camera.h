#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
    void moveForward(float distance);
    void moveRight(float distance);
    void rotate(float dx, float dy);

    glm::mat4 getViewMatrix() const;

    void zoom(float degrees);
    glm::mat4 getProjectionMatrix(float aspect) const;

private:
    glm::vec3 position{0.0f, 0.0f, 6.0f};
    glm::vec3 front{0.0f, 0.0f, -1.0f};
    static constexpr glm::vec3 up{0.0f, 1.0f, 0.0f};

    float yaw = -90.0f;
    float pitch = 0.0f;

    float fov = 45.0f;
};