#ifndef INSPECTA_RENDERER_GRAPHICS_PIPELINE_HPP
#define INSPECTA_RENDERER_GRAPHICS_PIPELINE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;
class Swapchain;

class GraphicsPipeline {
public:
    GraphicsPipeline(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const Swapchain& swapchain
    );

    ~GraphicsPipeline() = default;

    GraphicsPipeline(const GraphicsPipeline&) = delete;
    GraphicsPipeline& operator=(const GraphicsPipeline&) = delete;

    const vk::raii::Pipeline& getHandle() const noexcept;
    const vk::raii::PipelineLayout& getLayout() const noexcept;
    const vk::raii::DescriptorSetLayout&
    getDescriptorSetLayout() const noexcept;

private:
    vk::raii::DescriptorSetLayout descriptorSetLayout {nullptr};
    vk::raii::PipelineLayout pipelineLayout {nullptr};
    vk::raii::Pipeline handle {nullptr};
};

}

#endif
