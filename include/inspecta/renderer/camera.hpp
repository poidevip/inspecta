/**
 * @file camera.hpp
 * @brief Declares the camera management class.
 *
 * Provides functionality for controlling a 3D camera, including orbiting,
 * panning, zooming, and resetting its position.
 */

#ifndef INSPECTA_RENDERER_CAMERA_HPP
#define INSPECTA_RENDERER_CAMERA_HPP

#include <glm/glm.hpp>

struct GLFWwindow;

namespace inspecta {

/**
 * @brief Manages a 3D camera and its movement.
 *
 * The Camera class implements an orbit camera that allows navigation
 * around a target point using mouse and keyboard input.
 *
 * It supports rotation, panning, zooming, and resetting to its
 * default configuration.
 */
class Camera {
public:
    /**
     * @brief Constructs a camera with its default configuration.
     *
     * Initializes the camera target, orientation, distance,
     * and movement sensitivities.
     */
    Camera() = default;

    /**
     * @brief Updates the camera using window input.
     *
     * Processes mouse and keyboard input to control camera rotation,
     * panning, zooming, and movement.
     *
     * @param window GLFW window used to retrieve input state.
     * @param scrollOffset Mouse scroll offset used for zooming.
     * @param deltaTime Time elapsed since the previous frame, in seconds.
     */
    void update(GLFWwindow* window, double scrollOffset, float deltaTime);

    /**
     * @brief Resets the camera to its default configuration.
     *
     * Restores the initial target, orientation, distance,
     * and interaction state.
     */
    void reset() noexcept;

    /**
     * @brief Calculates the camera view matrix.
     *
     * Computes the view transformation based on the camera's
     * target, orientation, and distance.
     *
     * @return glm::mat4 Camera view matrix.
     */
    glm::mat4 getViewMatrix() const;

    /**
     * @brief Retrieves the camera world position.
     *
     * Calculates the camera position based on its target,
     * orientation, and distance.
     *
     * @return glm::vec3 Camera position in world space.
     */
    glm::vec3 getPosition() const;

private:
    /**
     * @brief Target point around which the camera orbits.
     *
     * Represents the focal point of the camera in world space.
     */
    glm::vec3 target {0.0f, 0.0f, 0.0f};

    /**
     * @brief Horizontal camera rotation angle.
     *
     * Represents the camera's yaw angle in radians.
     */
    float yaw {glm::radians(45.0f)};

    /**
     * @brief Vertical camera rotation angle.
     *
     * Represents the camera's pitch angle in radians.
     */
    float pitch {glm::radians(35.0f)};

    /**
     * @brief Distance between the camera and its target.
     */
    float distance {4.5f};

    /**
     * @brief Previous mouse cursor horizontal position.
     *
     * Used to calculate mouse movement between frames.
     */
    double lastMouseX {0.0};

    /**
     * @brief Previous mouse cursor vertical position.
     *
     * Used to calculate mouse movement between frames.
     */
    double lastMouseY {0.0};

    /**
     * @brief Indicates whether the current mouse position is the first recorded position.
     *
     * Prevents unintended camera movement when starting mouse interaction.
     */
    bool firstMouse {true};

    /**
     * @brief Indicates whether camera rotation is active.
     */
    bool rotating {false};

    /**
     * @brief Indicates whether camera panning is active.
     */
    bool panning {false};

    /**
     * @brief Camera movement speed.
     */
    float movementSpeed {3.0f};

    /**
     * @brief Mouse rotation sensitivity.
     */
    float mouseSensitivity {0.005f};

    /**
     * @brief Mouse scroll zoom sensitivity.
     */
    float zoomSensitivity {0.12f};

    /**
     * @brief Mouse panning sensitivity.
     */
    float panSensitivity {0.0025f};

    /**
     * @brief Minimum allowed distance between the camera and its target.
     */
    static constexpr float MIN_DISTANCE = 1.0f;

    /**
     * @brief Maximum allowed distance between the camera and its target.
     */
    static constexpr float MAX_DISTANCE = 30.0f;

    /**
     * @brief Indicates whether the camera reset input is currently pressed.
     *
     * Used to prevent repeated reset operations while the input remains active.
     */
    bool resetPressed {false};
};

}

#endif