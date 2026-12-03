/**
 * @file index_buffer.hpp
 * @brief Declares the index buffer management class.
 *
 * Provides functionality for creating and managing a Vulkan index buffer
 * used to specify vertex indices during indexed drawing operations.
 */

#ifndef INSPECTA_RENDERER_INDEX_BUFFER_HPP
#define INSPECTA_RENDERER_INDEX_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>

#include <vector>
#include <cstdint>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Manages a Vulkan index buffer.
 *
 * The IndexBuffer class is responsible for creating a buffer containing
 * vertex indices and uploading the provided index data to GPU memory.
 *
 * It uses the Buffer class to manage the underlying Vulkan buffer
 * and its associated device memory.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying resources.
 */
class IndexBuffer {
public:
    /**
     * @brief Constructs an index buffer.
     *
     * Creates a Vulkan buffer with index buffer usage and uploads
     * the provided indices to its allocated memory.
     *
     * @param logicalDevice Logical device used to create and manage the buffer.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param indices Collection of vertex indices to upload.
     */
    IndexBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::vector<uint32_t>& indices
    );

    /**
     * @brief Destroys the IndexBuffer object.
     *
     * The underlying Vulkan resources are automatically released through RAII.
     */
    ~IndexBuffer() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the IndexBuffer object.
     */
    IndexBuffer(const IndexBuffer&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the IndexBuffer object.
     *
     * @return IndexBuffer& Reference to the current object.
     */
    IndexBuffer& operator=(const IndexBuffer&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan buffer handle.
     *
     * @return const vk::raii::Buffer& Constant reference to the index buffer.
     */
    const vk::raii::Buffer& getHandle() const noexcept;

    /**
     * @brief Retrieves the number of indices stored in the buffer.
     *
     * @return uint32_t Number of indices available for indexed drawing.
     */
    uint32_t getIndexCount() const noexcept;

private:
    /**
     * @brief Underlying Vulkan buffer.
     *
     * Manages the index buffer and its associated device memory.
     */
    Buffer buffer;

    /**
     * @brief Number of indices stored in the buffer.
     *
     * Represents the total number of indices available for drawing.
     */
    uint32_t indexCount {};
};

}

#endif // INSPECTA_RENDERER_INDEX_BUFFER_HPP