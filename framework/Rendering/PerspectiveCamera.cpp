#include "PerspectiveCamera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

PerspectiveCamera::PerspectiveCamera(const Frustrum& frustrum, const glm::vec3& position, const glm::vec3& lookAt, const glm::vec3& upVector)
    : CameraFrustrum(frustrum), LookAt(lookAt), UpVector(upVector)
{
    this->Position = position;
    RecalculateMatrix();
}

void PerspectiveCamera::RecalculateMatrix()
{
    // Calculate the perspective projection matrix
    ProjectionMatrix = glm::perspective(glm::radians(CameraFrustrum.angle), 
                                        CameraFrustrum.width / CameraFrustrum.height, 
                                        CameraFrustrum.near, CameraFrustrum.far);

    // Calculate the view matrix using LookAt and Position
    ViewMatrix = glm::lookAt(Position, LookAt, UpVector);

    // Combine projection and view matrices
    ViewProjectionMatrix = ProjectionMatrix * ViewMatrix;
}
