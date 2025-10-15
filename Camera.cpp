#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Camera::view() const {
    return glm::lookAt(pos, target, up);
}

glm::mat4 Camera::proj() const {
    float aspect = (float)width / (float)height;
    if (ortho) {
        float h = orthoSize;
        float w = h * aspect;
        return glm::ortho(-w, w, -h, h, 0.01f, 100.0f);
    }
    else {
        return glm::perspective(glm::radians(fovDeg), aspect, 0.1f, 100.0f);
    }
}

glm::mat4 Camera::vp() const {
    return proj() * view();
}
