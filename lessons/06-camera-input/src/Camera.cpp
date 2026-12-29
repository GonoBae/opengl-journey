#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>

void Camera::moveForward(float distance)
{
    position += front * distance;
}

void Camera::moveRight(float distance)
{
    const glm::vec3 right = glm::normalize(
        glm::cross(front, up)
    );

    position += right * distance;
}

void Camera::rotate(float dx, float dy)
{
    constexpr float sensitivity = 0.1f;

    yaw += dx * sensitivity;
    pitch += dy * sensitivity;

    pitch = glm::clamp(pitch, -89.0f, 89.0f);

    const float y = glm::radians(yaw);
    const float p = glm::radians(pitch);

    front = glm::normalize(glm::vec3(
        glm::cos(y) * glm::cos(p),
        glm::sin(p),
        glm::sin(y) * glm::cos(p)
    ));
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(
        position,
        position + front,
        up
    );
}

void Camera::zoom(float degrees)
{
    fov = glm::clamp(fov - degrees, 15.0f, 90.0f);
}

glm::mat4 Camera::getProjectionMatrix(float aspect) const
{
    return glm::perspective(
        glm::radians(fov),
        aspect,
        0.1f,
        100.0f
    );
}
