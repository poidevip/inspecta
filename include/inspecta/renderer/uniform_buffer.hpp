/**
 * @file uniform_buffer.hpp
 * @brief Declares the uniform buffer object and management class.
 *
 * Provides functionality for storing and updating uniform data
 * transferred from the CPU to the GPU for use in shaders.
 */

#ifndef INSPECTA_RENDERER_UNIFORM_BUFFER_HPP
#define INSPECTA_RENDERER_UNIFORM_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>

#include <glm/glm.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Stores the uniform data used by the shaders.
 *
 * The UniformBufferObject structure contains transformation matrices,
 * lighting parameters, camera information, and material properties.
 *
 * Each member is aligned to 16 bytes to satisfy the alignment
 * requirements commonly used by Vulkan shader interfaces.
 */
struct UniformBufferObject {
    /**
     * @brief Model transformation matrix.
     *
     * Transforms vertices from model space to world space.
     */
    alignas(16) glm::mat4 model;

    /**
     * @brief View transformation matrix.
     *
     * Transforms vertices from world space to camera space.
     */
    alignas(16) glm::mat4 view;

    /**
     * @brief Projection transformation matrix.
     *
     * Transforms vertices from camera space to clip space.
     */
    alignas(16) glm::mat4 proj;

    /**
     * @brief Direction of the light source.
     */
    alignas(16) glm::vec4 lightDirection;

    /**
     * @brief Color and intensity of the light source.
     */
    alignas(16) glm::vec4 lightColor;

    /**
     * @brief Ambient lighting color and intensity.
     */
    alignas(16) glm::vec4 ambientColor;

    /**
     * @brief Position of the camera in world space.
     */
    alignas(16) glm::vec4 cameraPosition;

    /**
     * @brief Material rendering properties.
     *
     * Stores additional material parameters passed to the shaders.
     */
    alignas(16) glm::vec4 materialProperties;
};

/**
 * @brief Manages a Vulkan uniform buffer.
 *
 * The UniformBuffer class is responsible for creating and managing
 * a GPU buffer containing uniform data used by shaders.
 *
 * It provides functionality for updating the buffer contents
 * and retrieving the underlying Vulkan buffer handle.
 */
class UniformBuffer {
public:
    /**
     * @brief Constructs a uniform buffer.
     *
     * Creates a Vulkan buffer sized to hold a UniformBufferObject
     * and allocates the required device memory.
     *
     * @param logicalDevice Logical device used to create and manage the buffer.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     */
    UniformBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice
    );

    /**
     * @brief Updates the uniform buffer contents.
     *
     * Uploads the provided uniform buffer object to GPU memory.
     *
     * @param ubo Uniform data to upload.
     */
    void update(const UniformBufferObject& ubo);

    /**
     * @brief Retrieves the underlying Vulkan buffer handle.
     *
     * @return const vk::raii::Buffer& Constant reference to the uniform buffer.
     */
    const vk::raii::Buffer& getHandle() const noexcept;

private:
    /**
     * @brief Underlying Vulkan buffer.
     *
     * Manages the uniform buffer and its associated device memory.
     */
    Buffer buffer;
};

}

#endif