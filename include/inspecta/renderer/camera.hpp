#ifndef INSPECTA_RENDERER_CAMERA_HPP
#define INSPECTA_RENDERER_CAMERA_HPP

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct GLFWwindow;

namespace inspecta {

class Camera {
public:
    Camera() = default;

    void update(GLFWwindow* window, double scrollOffset);

    glm::mat4 getViewMatrix() const;

private:
    glm::vec3 target {0.0f, 0.0f, 0.0f};

    float yaw {glm::radians(45.0f)};
    float pitch {glm::radians(35.0f)};
    float distance {4.5f};

    double lastMouseX {0.0};
    double lastMouseY {0.0};

    bool firstMouse {true};
    bool rotating {false};

    static constexpr float mouseSensitivity = 0.005f;
    static constexpr float zoomSensitivity = 0.12f;
};

}

#endif
