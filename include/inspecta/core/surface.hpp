#ifndef INSPECTA_CORE_SURFACE_HPP
#define INSPECTA_CORE_SURFACE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class Instance;
class Window;

class Surface {
    public:

    Surface(const Instance& instance, const Window& window);
    ~Surface() = default;

    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;

    const vk::raii::SurfaceKHR& getHandle() const noexcept;

    private:

    vk::raii::SurfaceKHR handle {nullptr};
};

}

#endif // INSPECTA_CORE_SURFACE_HPP
