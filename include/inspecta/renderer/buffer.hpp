/**
 * @file buffer.hpp
 * @brief Declares the Vulkan buffer management class.
 *
 * Provides functionality for creating, managing, and uploading data
 * to Vulkan buffers, including their associated device memory.
 */

#ifndef INSPECTA_RENDERER_BUFFER_HPP
#define INSPECTA_RENDERER_BUFFER_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Manages a Vulkan buffer and its associated device memory.
 *
 * The Buffer class is responsible for creating a Vulkan buffer,
 * allocating and binding the required device memory, and uploading
 * data to the buffer.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class Buffer {
public:
    /**
     * @brief Constructs a Vulkan buffer.
     *
     * Creates a buffer with the specified size and usage flags,
     * allocates the required device memory, and binds it to the buffer.
     *
     * @param logicalDevice Logical device used to create and manage the buffer.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param size Size of the buffer in bytes.
     * @param usage Flags specifying the intended usage of the buffer.
     */
    Buffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        vk::DeviceSize size,
        vk::BufferUsageFlags usage
    );

    /**
     * @brief Destroys the Buffer object.
     *
     * The Vulkan buffer and its associated device memory are
     * automatically released through RAII.
     */
    ~Buffer() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Buffer object.
     */
    Buffer(const Buffer&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Buffer object.
     *
     * @return Buffer& Reference to the current object.
     */
    Buffer& operator=(const Buffer&) = delete;

    /**
     * @brief Uploads data to the buffer.
     *
     * Copies the specified data into the buffer's allocated device memory.
     *
     * @param data Pointer to the source data.
     * @param size Number of bytes to upload.
     */
    void upload(const void* data, vk::DeviceSize size);

    /**
     * @brief Retrieves the underlying Vulkan buffer handle.
     *
     * @return const vk::raii::Buffer& Constant reference to the Vulkan buffer.
     */
    const vk::raii::Buffer& getHandle() const noexcept;

private:
    /**
     * @brief Vulkan device memory allocation.
     *
     * Represents the device memory allocated and bound to the buffer.
     */
    vk::raii::DeviceMemory memory {nullptr};

    /**
     * @brief Vulkan RAII buffer handle.
     *
     * Represents the created Vulkan buffer.
     */
    vk::raii::Buffer handle {nullptr};

    /**
     * @brief Size of the buffer in bytes.
     *
     * Stores the total size of the allocated buffer.
     */
    vk::DeviceSize size {};
};

}

#endif // INSPECTA_RENDERER_BUFFER_HPP