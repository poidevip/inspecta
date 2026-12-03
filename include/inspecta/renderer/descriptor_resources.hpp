/**
 * @file descriptor_resources.hpp
 * @brief Declares the Vulkan descriptor resources management class.
 *
 * Provides functionality for creating and managing descriptor pools
 * and descriptor sets used to bind uniform buffers and textures
 * to graphics pipelines.
 */

#ifndef INSPECTA_RENDERER_DESCRIPTOR_RESOURCES_HPP
#define INSPECTA_RENDERER_DESCRIPTOR_RESOURCES_HPP

#include <vulkan/vulkan_raii.hpp>

#include <vector>
#include <cstdint>

namespace inspecta {

class LogicalDevice;
class GraphicsPipeline;
class UniformBuffer;
class Texture;

/**
 * @brief Manages Vulkan descriptor pools and descriptor sets.
 *
 * The DescriptorResources class is responsible for allocating and
 * managing descriptor sets used by the graphics pipeline.
 *
 * It associates uniform buffers and textures with their corresponding
 * descriptor bindings and maintains separate descriptor sets for
 * each frame in flight and material.
 */
class DescriptorResources {
public:
    /**
     * @brief Constructs the descriptor resources.
     *
     * Creates a descriptor pool and allocates descriptor sets
     * according to the graphics pipeline layout, uniform buffers,
     * and textures.
     *
     * @param logicalDevice Logical device used to create and manage the resources.
     * @param pipeline Graphics pipeline providing the descriptor set layout.
     * @param uniformBuffers Collection of uniform buffers associated with each frame.
     * @param textures Collection of textures associated with the materials.
     */
    DescriptorResources(
        const LogicalDevice& logicalDevice,
        const GraphicsPipeline& pipeline,
        const std::vector<UniformBuffer*>& uniformBuffers,
        const std::vector<Texture*>& textures
    );

    /**
     * @brief Retrieves a descriptor set.
     *
     * Returns the descriptor set associated with the specified frame
     * and material.
     *
     * @param frame Index of the frame in flight.
     * @param material Index of the material.
     *
     * @return const vk::raii::DescriptorSet& Constant reference to the descriptor set.
     */
    const vk::raii::DescriptorSet& getSet(
        uint32_t frame,
        uint32_t material
    ) const;

private:
    /**
     * @brief Vulkan descriptor pool.
     *
     * Manages the allocation and lifetime of the descriptor sets.
     */
    vk::raii::DescriptorPool pool{nullptr};

    /**
     * @brief Number of materials.
     *
     * Stores the total number of materials for which descriptor sets
     * are allocated.
     */
    uint32_t materialCount{0};

    /**
     * @brief Collection of allocated descriptor sets.
     *
     * Contains the descriptor sets associated with each frame
     * in flight and material.
     */
    std::vector<vk::raii::DescriptorSet> descriptorSets;
};

}

#endif