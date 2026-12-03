
#include <inspecta/window.hpp>

#include <GLFW/glfw3.h>

#include <stdexcept>

namespace inspecta {

Window::Window(uint32_t width, uint32_t height, const char* title)
{
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW!");
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    handle = glfwCreateWindow(
        static_cast<int>(width),
        static_cast<int>(height),
        title,
        nullptr,
        nullptr
    );

    if (!handle) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window!");
    }

    glfwSetWindowUserPointer(handle, this);
    glfwSetFramebufferSizeCallback(handle, framebufferResizeCallback);
    glfwSetScrollCallback(handle, scrollCallback);
}

Window::~Window()
{
    if (handle) {
        glfwDestroyWindow(handle);
    }

    glfwTerminate();
}

bool Window::shouldClose() const noexcept
{
    return glfwWindowShouldClose(handle);
}

void Window::pollEvents() const
{
    glfwPollEvents();
}

void Window::waitEvents() const
{
    glfwWaitEvents();
}

GLFWwindow* Window::getHandle() const noexcept
{
    return handle;
}

bool Window::wasResized() const noexcept
{
    return framebufferResized;
}

void Window::resetResized() noexcept
{
    framebufferResized = false;
}

void Window::framebufferResizeCallback(GLFWwindow* window, int, int)
{
    auto* instance = static_cast<Window*>(
        glfwGetWindowUserPointer(window)
    );

    instance->framebufferResized = true;
}

double Window::consumeScrollOffset() noexcept
{
    const double result = scrollOffset;
    scrollOffset = 0.0;
    return result;
}

void Window::scrollCallback(
    GLFWwindow* window,
    double,
    double yOffset
)
{
    auto* instance = static_cast<Window*>(
        glfwGetWindowUserPointer(window)
    );

    instance->scrollOffset += yOffset;
}

}
