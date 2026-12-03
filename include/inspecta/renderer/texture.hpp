/**
 * @file texture.hpp
 * @brief Declares the Vulkan texture management class.
 *
 * Provides functionality for loading image data and creating Vulkan
 * textures, including their associated device memory, image views,
 * and samplers.
 */

#ifndef INSPECTA_RENDERER_TEXTURE_HPP
#define INSPECTA_RENDERER_TEXTURE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <string>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Manages a Vulkan texture and its associated resources.
 *
 * The Texture class is responsible for loading image data from a file,
 * creating a Vulkan image, allocating and binding device memory,
 * and creating the corresponding image view and sampler.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class Texture {
public:
    /**
     * @brief Constructs a texture from an image file.
     *
     * Loads the specified image, creates a Vulkan image,
     * allocates and binds the required device memory, and creates
     * an image view and sampler for texture sampling.
     *
     * @param logicalDevice Logical device used to create and manage the texture resources.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param filename Path to the image file.
     */
    Texture(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::string& filename
    );

    /**
     * @brief Destroys the Texture object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~Texture() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Texture object.
     */
    Texture(const Texture&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Texture object.
     *
     * @return Texture& Reference to the current object.
     */
    Texture& operator=(const Texture&) = delete;

    /**
     * @brief Retrieves the Vulkan texture image view.
     *
     * Provides access to the texture image for descriptor binding
     * and shader sampling.
     *
     * @return const vk::raii::ImageView& Constant reference to the image view.
     */
    const vk::raii::ImageView& getImageView() const noexcept;

    /**
     * @brief Retrieves the Vulkan texture sampler.
     *
     * Provides the sampler configuration used when sampling
     * the texture in shaders.
     *
     * @return const vk::raii::Sampler& Constant reference to the texture sampler.
     */
    const vk::raii::Sampler& getSampler() const noexcept;

private:
    /**
     * @brief Vulkan texture image.
     *
     * Represents the image storing the texture data.
     */
    vk::raii::Image image {nullptr};

    /**
     * @brief Device memory allocated for the texture image.
     *
     * Represents the memory bound to the Vulkan texture image.
     */
    vk::raii::DeviceMemory memory {nullptr};

    /**
     * @brief Vulkan texture image view.
     *
     * Provides access to the texture image for shader resource usage.
     */
    vk::raii::ImageView imageView {nullptr};

    /**
     * @brief Vulkan texture sampler.
     *
     * Defines how the texture is sampled, including filtering
     * and addressing behavior.
     */
    vk::raii::Sampler sampler {nullptr};
};

}

#endif