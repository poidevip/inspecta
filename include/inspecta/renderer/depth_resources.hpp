/**
 * @file depth_resources.hpp
 * @brief Declares the Vulkan depth resources management class.
 *
 * Provides functionality for creating and managing depth buffer resources,
 * including the depth image, its associated device memory, and image view.
 */

#ifndef INSPECTA_RENDERER_DEPTH_RESOURCES_HPP
#define INSPECTA_RENDERER_DEPTH_RESOURCES_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class PhysicalDevice;
class LogicalDevice;
class Swapchain;

/**
 * @brief Manages Vulkan depth buffer resources.
 *
 * The DepthResources class is responsible for creating and managing
 * the depth image used during rendering, allocating and binding its
 * associated device memory, and creating the corresponding image view.
 *
 * The depth buffer is configured according to the swapchain dimensions
 * and a supported depth format selected from the physical device.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class DepthResources {
public:
    /**
     * @brief Constructs the depth buffer resources.
     *
     * Creates a depth image compatible with the swapchain dimensions,
     * allocates and binds the required device memory, and creates
     * an image view for framebuffer attachment usage.
     *
     * @param physicalDevice Physical device used to query supported depth formats and memory properties.
     * @param logicalDevice Logical device used to create and manage the resources.
     * @param swapchain Swapchain providing the image dimensions.
     */
    DepthResources(
        const PhysicalDevice& physicalDevice,
        const LogicalDevice& logicalDevice,
        const Swapchain& swapchain
    );

    /**
     * @brief Destroys the DepthResources object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~DepthResources() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the DepthResources object.
     */
    DepthResources(const DepthResources&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the DepthResources object.
     *
     * @return DepthResources& Reference to the current object.
     */
    DepthResources& operator=(const DepthResources&) = delete;

    /**
     * @brief Retrieves the depth image.
     *
     * @return const vk::raii::Image& Constant reference to the depth image.
     */
    const vk::raii::Image& getImage() const noexcept;

    /**
     * @brief Retrieves the device memory allocated for the depth image.
     *
     * @return const vk::raii::DeviceMemory& Constant reference to the allocated device memory.
     */
    const vk::raii::DeviceMemory& getMemory() const noexcept;

    /**
     * @brief Retrieves the depth image view.
     *
     * @return const vk::raii::ImageView& Constant reference to the depth image view.
     */
    const vk::raii::ImageView& getImageView() const noexcept;

    /**
     * @brief Retrieves the depth image format.
     *
     * @return vk::Format Format used by the depth image.
     */
    vk::Format getFormat() const noexcept;

private:
    /**
     * @brief Vulkan depth image.
     *
     * Represents the image used as the depth attachment during rendering.
     */
    vk::raii::Image image {nullptr};

    /**
     * @brief Device memory allocated for the depth image.
     *
     * Represents the memory bound to the depth image.
     */
    vk::raii::DeviceMemory memory {nullptr};

    /**
     * @brief Vulkan depth image view.
     *
     * Provides access to the depth image for use as a framebuffer attachment.
     */
    vk::raii::ImageView imageView {nullptr};

    /**
     * @brief Format of the depth image.
     *
     * Stores the Vulkan format selected for the depth buffer.
     */
    vk::Format format {vk::Format::eUndefined};
};

}

#endif