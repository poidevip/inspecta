
#include <inspecta/renderer/camera.hpp>

#include <GLFW/glfw3.h>

#include <glm/ext/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

namespace inspecta {

void Camera::update(GLFWwindow* window, double scrollOffset)
{
    // Mouse orbit

    const bool mousePressed =
        glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)
        == GLFW_PRESS;

    if (mousePressed) {
        double mouseX = 0.0;
        double mouseY = 0.0;

        glfwGetCursorPos(window, &mouseX, &mouseY);

        if (firstMouse || !rotating) {
            lastMouseX = mouseX;
            lastMouseY = mouseY;
            firstMouse = false;
        }
        else {
            const double deltaX = mouseX - lastMouseX;
            const double deltaY = mouseY - lastMouseY;

            yaw -= static_cast<float>(deltaX) * mouseSensitivity;
            pitch -= static_cast<float>(deltaY) * mouseSensitivity;

            pitch = std::clamp(
                pitch,
                glm::radians(-89.0f),
                glm::radians(89.0f)
            );

            lastMouseX = mouseX;
            lastMouseY = mouseY;
        }
    }
    else {
        firstMouse = true;
    }

    rotating = mousePressed;

    // Scroll zoom

    distance *= std::exp(
        static_cast<float>(-scrollOffset) * zoomSensitivity
    );

    distance = std::clamp(distance, 1.0f, 30.0f);
}

glm::mat4 Camera::getViewMatrix() const
{
    const float cosPitch = std::cos(pitch);

    const glm::vec3 position = target + glm::vec3(
        distance * cosPitch * std::cos(yaw),
        distance * cosPitch * std::sin(yaw),
        distance * std::sin(pitch)
    );

    return glm::lookAt(
        position,
        target,
        glm::vec3(0.0f, 0.0f, 1.0f)
    );
}

}
