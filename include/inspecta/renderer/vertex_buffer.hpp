/**
 * @file vertex_buffer.hpp
 * @brief Declares the vertex buffer management class.
 *
 * Provides functionality for creating and managing a Vulkan vertex buffer
 * used to store vertex data for rendering operations.
 */

#ifndef INSPECTA_RENDERER_VERTEX_BUFFER_HPP
#define INSPECTA_RENDERER_VERTEX_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>
#include <inspecta/renderer/vertex.hpp>

#include <vector>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Manages a Vulkan vertex buffer.
 *
 * The VertexBuffer class is responsible for creating a buffer containing
 * vertex data and uploading the provided vertices to GPU memory.
 *
 * It uses the Buffer class to manage the underlying Vulkan buffer
 * and its associated device memory.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying resources.
 */
class VertexBuffer {
public:
    /**
     * @brief Constructs a vertex buffer.
     *
     * Creates a Vulkan buffer with vertex buffer usage and uploads
     * the provided vertex data to its allocated memory.
     *
     * @param logicalDevice Logical device used to create and manage the buffer.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param vertices Collection of vertices to upload.
     */
    VertexBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::vector<Vertex>& vertices
    );

    /**
     * @brief Destroys the VertexBuffer object.
     *
     * The underlying Vulkan resources are automatically released through RAII.
     */
    ~VertexBuffer() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the VertexBuffer object.
     */
    VertexBuffer(const VertexBuffer&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the VertexBuffer object.
     *
     * @return VertexBuffer& Reference to the current object.
     */
    VertexBuffer& operator=(const VertexBuffer&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan buffer handle.
     *
     * @return const vk::raii::Buffer& Constant reference to the vertex buffer.
     */
    const vk::raii::Buffer& getHandle() const noexcept;

    /**
     * @brief Retrieves the number of vertices stored in the buffer.
     *
     * @return uint32_t Number of vertices available for drawing.
     */
    uint32_t getVertexCount() const noexcept;

private:
    /**
     * @brief Underlying Vulkan buffer.
     *
     * Manages the vertex buffer and its associated device memory.
     */
    Buffer buffer;

    /**
     * @brief Number of vertices stored in the buffer.
     *
     * Represents the total number of vertices available for drawing.
     */
    uint32_t vertexCount {};
};

}

#endif // INSPECTA_RENDERER_VERTEX_BUFFER_HPP