/**
 * @file graphics_pipeline.hpp
 * @brief Declares the Vulkan graphics pipeline management class.
 *
 * Provides functionality for creating and managing the graphics pipeline,
 * including its pipeline layout and descriptor set layout.
 */

#ifndef INSPECTA_RENDERER_GRAPHICS_PIPELINE_HPP
#define INSPECTA_RENDERER_GRAPHICS_PIPELINE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;
class Swapchain;

/**
 * @brief Manages the Vulkan graphics pipeline and its associated layouts.
 *
 * The GraphicsPipeline class is responsible for creating the descriptor
 * set layout, pipeline layout, and graphics pipeline required for rendering.
 *
 * The pipeline is configured using the selected physical device,
 * logical device, and swapchain properties.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class GraphicsPipeline {
public:
    /**
     * @brief Constructs the graphics pipeline.
     *
     * Creates the descriptor set layout, pipeline layout, and graphics
     * pipeline using the provided device and swapchain configuration.
     *
     * @param logicalDevice Logical device used to create the pipeline resources.
     * @param physicalDevice Physical device used to query supported capabilities.
     * @param swapchain Swapchain providing the image format and extent.
     */
    GraphicsPipeline(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const Swapchain& swapchain
    );

    /**
     * @brief Destroys the GraphicsPipeline object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~GraphicsPipeline() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the GraphicsPipeline object.
     */
    GraphicsPipeline(const GraphicsPipeline&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the GraphicsPipeline object.
     *
     * @return GraphicsPipeline& Reference to the current object.
     */
    GraphicsPipeline& operator=(const GraphicsPipeline&) = delete;

    /**
     * @brief Retrieves the Vulkan graphics pipeline handle.
     *
     * @return const vk::raii::Pipeline& Constant reference to the graphics pipeline.
     */
    const vk::raii::Pipeline& getHandle() const noexcept;

    /**
     * @brief Retrieves the Vulkan pipeline layout.
     *
     * The pipeline layout defines the descriptor sets and push constant
     * ranges accessible to the graphics pipeline.
     *
     * @return const vk::raii::PipelineLayout& Constant reference to the pipeline layout.
     */
    const vk::raii::PipelineLayout& getLayout() const noexcept;

    /**
     * @brief Retrieves the Vulkan descriptor set layout.
     *
     * Defines the descriptor bindings used by the graphics pipeline.
     *
     * @return const vk::raii::DescriptorSetLayout&
     * Constant reference to the descriptor set layout.
     */
    const vk::raii::DescriptorSetLayout&
    getDescriptorSetLayout() const noexcept;

private:
    /**
     * @brief Vulkan descriptor set layout.
     *
     * Defines the types and bindings of descriptors accessible
     * to the graphics pipeline.
     */
    vk::raii::DescriptorSetLayout descriptorSetLayout {nullptr};

    /**
     * @brief Vulkan pipeline layout.
     *
     * Defines the descriptor set layouts and push constant ranges
     * used by the graphics pipeline.
     */
    vk::raii::PipelineLayout pipelineLayout {nullptr};

    /**
     * @brief Vulkan graphics pipeline.
     *
     * Represents the configured graphics pipeline used to execute
     * rendering commands.
     */
    vk::raii::Pipeline handle {nullptr};
};

}

#endif