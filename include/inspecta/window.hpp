/**
 * @file window.hpp
 * @brief Declares the application window management class.
 *
 * Provides functionality for creating and managing a GLFW window,
 * handling window events, detecting framebuffer resizing, and
 * processing mouse scroll input.
 */

#ifndef INSPECTA_WINDOW_HPP
#define INSPECTA_WINDOW_HPP

#include <cstdint>

struct GLFWwindow;

namespace inspecta {

/**
 * @brief Manages the application window and its events.
 *
 * The Window class is responsible for creating and managing a GLFW window.
 * It provides functionality for polling and waiting for events, checking
 * the window close state, detecting framebuffer resizing, and handling
 * mouse scroll input.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying GLFW window.
 */
class Window {
    public:

    /**
     * @brief Constructs an application window.
     *
     * Initializes GLFW and creates a window with the specified
     * dimensions and title.
     *
     * @param width Initial window width in pixels.
     * @param height Initial window height in pixels.
     * @param title Window title.
     */
    Window(uint32_t width, uint32_t height, const char* title);

    /**
     * @brief Destroys the application window.
     *
     * Destroys the GLFW window and releases the associated resources.
     */
    ~Window();

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Window object.
     */
    Window(const Window&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Window object.
     *
     * @return Window& Reference to the current object.
     */
    Window& operator=(const Window&) = delete;

    /**
     * @brief Checks whether the window should close.
     *
     * @return bool True if the window has been requested to close, false otherwise.
     */
    bool shouldClose() const noexcept;

    /**
     * @brief Processes pending window events.
     *
     * Polls the event queue and processes all currently available events.
     */
    void pollEvents() const;

    /**
     * @brief Waits for incoming window events.
     *
     * Blocks execution until at least one event is received.
     */
    void waitEvents() const;

    /**
     * @brief Retrieves the underlying GLFW window handle.
     *
     * @return GLFWwindow* Pointer to the GLFW window.
     */
    GLFWwindow* getHandle() const noexcept;

    /**
     * @brief Checks whether the framebuffer has been resized.
     *
     * @return bool True if a framebuffer resize has been detected, false otherwise.
     */
    bool wasResized() const noexcept;

    /**
     * @brief Resets the framebuffer resize flag.
     *
     * Clears the resize state after the application has handled
     * the framebuffer resize.
     */
    void resetResized() noexcept;

    /**
     * @brief Retrieves and resets the accumulated mouse scroll offset.
     *
     * Returns the accumulated vertical scroll offset and resets
     * it to zero.
     *
     * @return double Accumulated mouse scroll offset.
     */
    double consumeScrollOffset() noexcept;

    private:

    /**
     * @brief GLFW framebuffer resize callback.
     *
     * Called when the window framebuffer dimensions change.
     * Updates the framebuffer resize state.
     *
     * @param window GLFW window that triggered the callback.
     * @param width New framebuffer width in pixels.
     * @param height New framebuffer height in pixels.
     */
    static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    /**
     * @brief GLFW mouse scroll callback.
     *
     * Called when the mouse scroll wheel is used.
     * Accumulates the vertical scroll offset for camera interaction.
     *
     * @param window GLFW window that triggered the callback.
     * @param xOffset Horizontal scroll offset.
     * @param yOffset Vertical scroll offset.
     */
    static void scrollCallback(
        GLFWwindow* window,
        double xOffset,
        double yOffset
    );

    /**
     * @brief Accumulated mouse scroll offset.
     *
     * Stores the vertical scroll offset received from mouse scroll events.
     */
    double scrollOffset {0.0};

    /**
     * @brief Underlying GLFW window handle.
     *
     * Represents the GLFW window managed by this class.
     */
    GLFWwindow* handle {nullptr};

    /**
     * @brief Indicates whether the framebuffer has been resized.
     *
     * Updated by the framebuffer resize callback and reset after
     * the application handles the resize.
     */
    bool framebufferResized {false};
};

}

#endif // INSPECTA_WINDOW_HPP