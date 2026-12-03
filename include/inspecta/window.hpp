#ifndef INSPECTA_WINDOW_HPP
#define INSPECTA_WINDOW_HPP

#include <cstdint>

struct GLFWwindow;

namespace inspecta {

class Window {
    public:

    Window(uint32_t width, uint32_t height, const char* title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const noexcept;

    void pollEvents() const;
    void waitEvents() const;

    GLFWwindow* getHandle() const noexcept;

    bool wasResized() const noexcept;
    void resetResized() noexcept;

    double consumeScrollOffset() noexcept;

    private:

    static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    static void scrollCallback(
        GLFWwindow* window,
        double xOffset,
        double yOffset
    );

double scrollOffset {0.0};

    GLFWwindow* handle {nullptr};

    bool framebufferResized {false};
};

}

#endif // INSPECTA_WINDOW_HPP
