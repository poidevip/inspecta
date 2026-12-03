#include <inspecta/renderer/camera.hpp>

#include <GLFW/glfw3.h>

#include <glm/ext/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

namespace inspecta {

void Camera::reset() noexcept
{
    target = glm::vec3(0.0f, 0.0f, 0.0f);

    yaw = glm::radians(45.0f);
    pitch = glm::radians(35.0f);
    distance = 4.5f;

    firstMouse = true;
    rotating = false;
    panning = false;
}

void Camera::update(
    GLFWwindow* window,
    double scrollOffset,
    float deltaTime
)
{
    // Keep movement stable if a frame takes unusually long.
    deltaTime = std::clamp(deltaTime, 0.0f, 0.05f);

    // --------------------------------------------------
    // Mouse orbit and panning
    // --------------------------------------------------

    const bool resetDown =
        glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;

    if (resetDown && !resetPressed) {
        reset();
    }

    resetPressed = resetDown;

    const bool leftPressed =
        glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)
        == GLFW_PRESS;

    const bool rightPressed =
        glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT)
        == GLFW_PRESS;

    const bool orbiting = leftPressed;
    const bool panningNow = !leftPressed && rightPressed;

    if (orbiting || panningNow) {
        double mouseX = 0.0;
        double mouseY = 0.0;

        glfwGetCursorPos(window, &mouseX, &mouseY);

        // Reset mouse position when changing interaction modes.
        if (firstMouse ||
            orbiting != rotating ||
            panningNow != panning)
        {
            lastMouseX = mouseX;
            lastMouseY = mouseY;
            firstMouse = false;
        }
        else {
            const float deltaX =
                static_cast<float>(mouseX - lastMouseX);

            const float deltaY =
                static_cast<float>(mouseY - lastMouseY);

            if (orbiting) {
                yaw -= deltaX * mouseSensitivity;
                pitch -= deltaY * mouseSensitivity;

                pitch = std::clamp(
                    pitch,
                    glm::radians(-89.0f),
                    glm::radians(89.0f)
                );
            }
            else if (panningNow) {
                const glm::vec3 right{
                    -std::sin(yaw),
                    std::cos(yaw),
                    0.0f
                };

                const glm::vec3 forward{
                    -std::cos(yaw),
                    -std::sin(yaw),
                    0.0f
                };

                const glm::vec3 cameraUp{
                    std::cos(yaw) * std::sin(pitch),
                    std::sin(yaw) * std::sin(pitch),
                    std::cos(pitch)
                };

                const float panSpeed =
                    distance * panSensitivity;

                target -= right * deltaX * panSpeed;
                target += cameraUp * deltaY * panSpeed;
            }

            lastMouseX = mouseX;
            lastMouseY = mouseY;
        }
    }
    else {
        firstMouse = true;
    }

    rotating = orbiting;
    panning = panningNow;

    // --------------------------------------------------
    // Keyboard movement (AZERTY)
    // --------------------------------------------------

    const glm::vec3 forward{
        -std::cos(yaw),
        -std::sin(yaw),
        0.0f
    };

    const glm::vec3 right{
        -std::sin(yaw),
        std::cos(yaw),
        0.0f
    };

    glm::vec3 movement{0.0f};

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        movement += forward;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        movement -= forward;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        movement += right;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        movement -= right;
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        movement.z += 1.0f;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        movement.z -= 1.0f;
    }

    if (glm::length(movement) > 0.0f) {
        movement = glm::normalize(movement);

        target += movement * movementSpeed * deltaTime;
    }

    // --------------------------------------------------
    // Scroll zoom
    // --------------------------------------------------

    distance *= std::exp(
        static_cast<float>(-scrollOffset) * zoomSensitivity
    );

    distance = std::clamp(
        distance,
        MIN_DISTANCE,
        MAX_DISTANCE
    );
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(
        getPosition(),
        target,
        glm::vec3(0.0f, 0.0f, 1.0f)
    );
}

glm::vec3 Camera::getPosition() const
{
    const float cosPitch = std::cos(pitch);

    return target + glm::vec3(
        distance * cosPitch * std::cos(yaw),
        distance * cosPitch * std::sin(yaw),
        distance * std::sin(pitch)
    );
}

}
