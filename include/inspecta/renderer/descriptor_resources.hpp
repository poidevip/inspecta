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

class DescriptorResources {
public:
    DescriptorResources(
        const LogicalDevice& logicalDevice,
        const GraphicsPipeline& pipeline,
        const std::vector<UniformBuffer*>& uniformBuffers,
        const Texture& texture
    );

    const vk::raii::DescriptorSet& getSet(
        uint32_t frame
    ) const;

private:
    vk::raii::DescriptorPool pool {nullptr};

    std::vector<vk::raii::DescriptorSet> descriptorSets;
};

}

#endif
