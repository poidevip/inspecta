#ifndef INSPECTA_RENDERER_CAMERA_HPP
#define INSPECTA_RENDERER_CAMERA_HPP

#include <glm/glm.hpp>

struct GLFWwindow;

namespace inspecta {

class Camera {
public:
    Camera() = default;

    void update(GLFWwindow* window, double scrollOffset, float deltaTime);

    void reset() noexcept;

    glm::mat4 getViewMatrix() const;
    glm::vec3 getPosition() const;

private:
    glm::vec3 target {0.0f, 0.0f, 0.0f};

    float yaw {glm::radians(45.0f)};
    float pitch {glm::radians(35.0f)};
    float distance {4.5f};

    double lastMouseX {0.0};
    double lastMouseY {0.0};

    bool firstMouse {true};
    bool rotating {false};
    bool panning {false};

    float movementSpeed {3.0f};
    float mouseSensitivity {0.005f};
    float zoomSensitivity {0.12f};
    float panSensitivity {0.0025f};

    static constexpr float MIN_DISTANCE = 1.0f;
    static constexpr float MAX_DISTANCE = 30.0f;

    bool resetPressed {false};
};

}

#endif
