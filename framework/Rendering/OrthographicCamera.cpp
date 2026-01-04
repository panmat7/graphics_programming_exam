#include "OrthographicCamera.h"
#include <glm/gtc/matrix_transform.hpp>

OrthographicCamera::OrthographicCamera(const Frustrum& frustrum, const glm::vec3& position, float rotation)
    : CameraFrustrum(frustrum), Rotation(rotation)
{
    this->Position = position;
    RecalculateMatrix();
}

void OrthographicCamera::RecalculateMatrix()
{
    // Create the orthographic projection matrix
    ProjectionMatrix = glm::ortho(CameraFrustrum.left, CameraFrustrum.right, 
                                  CameraFrustrum.bottom, CameraFrustrum.top, 
                                  CameraFrustrum.near, CameraFrustrum.far);

    // Create the view matrix
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), Position) *
                          glm::rotate(glm::mat4(1.0f), glm::radians(Rotation), glm::vec3(0, 0, 1));

    ViewMatrix = glm::inverse(transform);

    // Combine projection and view matrices
    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}
