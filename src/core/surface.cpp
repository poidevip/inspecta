#include <inspecta/core/surface.hpp>

#include <inspecta/core/instance.hpp>
#include <inspecta/window.hpp>

#include <GLFW/glfw3.h>

#include <stdexcept>

namespace inspecta {

Surface::Surface(const Instance& instance, const Window& window)
{
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    const VkResult result = glfwCreateWindowSurface(
        *instance.getHandle(),
        window.getHandle(),
        nullptr,
        &surface
    );

    if (result != VK_SUCCESS) {
        throw std::runtime_error(
            "Failed to create Vulkan surface!"
        );
    }

    handle = vk::raii::SurfaceKHR(
        instance.getHandle(),
        surface
    );
}

const vk::raii::SurfaceKHR& Surface::getHandle() const noexcept
{
    return handle;
}

}
