/**
 * @file surface.hpp
 * @brief Declares the Vulkan surface management class.
 *
 * Provides functionality for creating and managing a Vulkan surface
 * associated with a window, enabling presentation of rendered images.
 */

#ifndef INSPECTA_CORE_SURFACE_HPP
#define INSPECTA_CORE_SURFACE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class Instance;
class Window;

/**
 * @brief Manages the lifetime of a Vulkan presentation surface.
 *
 * The Surface class is responsible for creating a Vulkan surface
 * associated with a window. The surface is used to establish the
 * connection between Vulkan and the window system for image presentation.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resource.
 */
class Surface {
    public:

    /**
     * @brief Constructs a Vulkan surface for the specified window.
     *
     * Creates a Vulkan surface using the provided Vulkan instance
     * and window.
     *
     * @param instance Vulkan instance used to create the surface.
     * @param window Window associated with the surface.
     */
    Surface(const Instance& instance, const Window& window);

    /**
     * @brief Destroys the Surface object.
     *
     * The Vulkan surface is automatically released through RAII.
     */
    ~Surface() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Surface object.
     */
    Surface(const Surface&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Surface object.
     *
     * @return Surface& Reference to the current object.
     */
    Surface& operator=(const Surface&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan surface handle.
     *
     * @return const vk::raii::SurfaceKHR& Constant reference to the Vulkan surface.
     */
    const vk::raii::SurfaceKHR& getHandle() const noexcept;

    private:

    /**
     * @brief Vulkan RAII surface handle.
     *
     * Represents the Vulkan surface associated with the window.
     */
    vk::raii::SurfaceKHR handle {nullptr};
};

}

#endif // INSPECTA_CORE_SURFACE_HPP