/**
 * @file swapchain.hpp
 * @brief Declares the Vulkan swapchain management class.
 *
 * Provides functionality for creating and managing the swapchain,
 * including its images, image views, format, and extent.
 */

#ifndef INSPECTA_RENDERER_SWAPCHAIN_HPP
#define INSPECTA_RENDERER_SWAPCHAIN_HPP

#include <vulkan/vulkan_raii.hpp>

#include <vector>

namespace inspecta {

class PhysicalDevice;
class LogicalDevice;
class Surface;
class Window;

/**
 * @brief Manages the Vulkan swapchain and its associated resources.
 *
 * The Swapchain class is responsible for creating a Vulkan swapchain
 * compatible with the selected physical device, logical device,
 * presentation surface, and application window.
 *
 * It manages the swapchain images and their corresponding image views,
 * and provides access to the swapchain format and extent.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class Swapchain {
public:
    /**
     * @brief Constructs a Vulkan swapchain.
     *
     * Queries the surface capabilities and selects suitable surface
     * format, presentation mode, and image extent before creating
     * the swapchain and its associated image views.
     *
     * @param physicalDevice Physical device used to query surface capabilities.
     * @param logicalDevice Logical device used to create the swapchain.
     * @param surface Presentation surface associated with the window.
     * @param window Window providing the desired swapchain dimensions.
     */
    Swapchain(
        const PhysicalDevice& physicalDevice,
        const LogicalDevice& logicalDevice,
        const Surface& surface,
        const Window& window
    );

    /**
     * @brief Destroys the Swapchain object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~Swapchain() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Swapchain object.
     */
    Swapchain(const Swapchain&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Swapchain object.
     *
     * @return Swapchain& Reference to the current object.
     */
    Swapchain& operator=(const Swapchain&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan swapchain handle.
     *
     * @return const vk::raii::SwapchainKHR& Constant reference to the swapchain.
     */
    const vk::raii::SwapchainKHR& getHandle() const noexcept;

    /**
     * @brief Retrieves the swapchain images.
     *
     * @return const std::vector<vk::Image>& Constant reference to the swapchain images.
     */
    const std::vector<vk::Image>& getImages() const noexcept;

    /**
     * @brief Retrieves the swapchain image views.
     *
     * @return const std::vector<vk::raii::ImageView>&
     * Constant reference to the swapchain image views.
     */
    const std::vector<vk::raii::ImageView>& getImageViews() const noexcept;

    /**
     * @brief Retrieves the swapchain image format.
     *
     * @return vk::Format Format used by the swapchain images.
     */
    vk::Format getImageFormat() const noexcept;

    /**
     * @brief Retrieves the swapchain image extent.
     *
     * @return vk::Extent2D Dimensions of the swapchain images.
     */
    vk::Extent2D getExtent() const noexcept;

private:
    /**
     * @brief Selects a suitable surface format.
     *
     * Searches the available surface formats and selects one
     * appropriate for the swapchain.
     *
     * @param formats Available surface formats.
     *
     * @return vk::SurfaceFormatKHR Selected surface format.
     */
    vk::SurfaceFormatKHR chooseSurfaceFormat(
        const std::vector<vk::SurfaceFormatKHR>& formats
    ) const;

    /**
     * @brief Selects a suitable presentation mode.
     *
     * Searches the available presentation modes and selects
     * the preferred mode for the swapchain.
     *
     * @param modes Available presentation modes.
     *
     * @return vk::PresentModeKHR Selected presentation mode.
     */
    vk::PresentModeKHR choosePresentMode(
        const std::vector<vk::PresentModeKHR>& modes
    ) const;

    /**
     * @brief Determines the swapchain image extent.
     *
     * Selects the appropriate image dimensions based on the surface
     * capabilities and the current window dimensions.
     *
     * @param capabilities Surface capabilities of the physical device.
     * @param window Window providing the desired dimensions.
     *
     * @return vk::Extent2D Selected swapchain image extent.
     */
    vk::Extent2D chooseExtent(
        const vk::SurfaceCapabilitiesKHR& capabilities,
        const Window& window
    ) const;

    /**
     * @brief Vulkan RAII swapchain handle.
     *
     * Represents the created Vulkan swapchain.
     */
    vk::raii::SwapchainKHR handle {nullptr};

    /**
     * @brief Collection of swapchain images.
     *
     * Contains the images retrieved from the created swapchain.
     */
    std::vector<vk::Image> images;

    /**
     * @brief Collection of swapchain image views.
     *
     * Contains the image views associated with each swapchain image.
     */
    std::vector<vk::raii::ImageView> imageViews;

    /**
     * @brief Format of the swapchain images.
     *
     * Stores the selected Vulkan image format.
     */
    vk::Format imageFormat {};

    /**
     * @brief Dimensions of the swapchain images.
     *
     * Stores the selected width and height of the swapchain.
     */
    vk::Extent2D extent {};
};

}

#endif