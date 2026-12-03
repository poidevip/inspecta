#include <inspecta/renderer/descriptor_resources.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/renderer/graphics_pipeline.hpp>
#include <inspecta/renderer/uniform_buffer.hpp>
#include <inspecta/renderer/texture.hpp>

#include <array>
#include <stdexcept>

namespace inspecta {

DescriptorResources::DescriptorResources(
    const LogicalDevice& logicalDevice,
    const GraphicsPipeline& pipeline,
    const std::vector<UniformBuffer*>& uniformBuffers,
    const std::vector<Texture*>& textures
)
{
    if (uniformBuffers.empty() || textures.empty()) {
        throw std::runtime_error(
            "Missing uniform buffers or material textures!"
        );
    }

    for (const auto* buffer : uniformBuffers) {
        if (!buffer) {
            throw std::runtime_error("Invalid uniform buffer!");
        }
    }

    for (const auto* texture : textures) {
        if (!texture) {
            throw std::runtime_error("Invalid material texture!");
        }
    }

    const auto& device = logicalDevice.getHandle();

    const uint32_t frameCount =
        static_cast<uint32_t>(uniformBuffers.size());

    materialCount =
        static_cast<uint32_t>(textures.size());

    const uint32_t setCount =
        frameCount * materialCount;

    // Descriptor pool

    const std::array poolSizes{
        vk::DescriptorPoolSize{
            .type = vk::DescriptorType::eUniformBuffer,
            .descriptorCount = setCount
        },
        vk::DescriptorPoolSize{
            .type = vk::DescriptorType::eCombinedImageSampler,
            .descriptorCount = setCount
        }
    };

    const vk::DescriptorPoolCreateInfo poolInfo{
        .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
        .maxSets = setCount,
        .poolSizeCount =
            static_cast<uint32_t>(poolSizes.size()),
        .pPoolSizes = poolSizes.data()
    };

    pool = vk::raii::DescriptorPool(device, poolInfo);

    // Allocate descriptor sets

    std::vector<vk::DescriptorSetLayout> layouts(
        setCount,
        *pipeline.getDescriptorSetLayout()
    );

    const vk::DescriptorSetAllocateInfo allocationInfo{
        .descriptorPool = *pool,
        .descriptorSetCount = setCount,
        .pSetLayouts = layouts.data()
    };

    descriptorSets = device.allocateDescriptorSets(
        allocationInfo
    );

    // Prepare descriptor writes

    std::vector<vk::DescriptorBufferInfo> bufferInfos;
    std::vector<vk::DescriptorImageInfo> imageInfos;
    std::vector<vk::WriteDescriptorSet> writes;

    bufferInfos.reserve(setCount);
    imageInfos.reserve(setCount);
    writes.reserve(setCount * 2);

    for (uint32_t frame = 0; frame < frameCount; ++frame) {
        for (uint32_t material = 0;
             material < materialCount;
             ++material)
        {
            const uint32_t setIndex =
                frame * materialCount + material;

            bufferInfos.push_back({
                .buffer = *uniformBuffers[frame]->getHandle(),
                .offset = 0,
                .range = sizeof(UniformBufferObject)
            });

            imageInfos.push_back({
                .sampler = *textures[material]->getSampler(),
                .imageView = *textures[material]->getImageView(),
                .imageLayout =
                    vk::ImageLayout::eShaderReadOnlyOptimal
            });

            writes.push_back({
                .dstSet = *descriptorSets[setIndex],
                .dstBinding = 0,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType =
                    vk::DescriptorType::eUniformBuffer,
                .pBufferInfo = &bufferInfos.back()
            });

            writes.push_back({
                .dstSet = *descriptorSets[setIndex],
                .dstBinding = 1,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType =
                    vk::DescriptorType::eCombinedImageSampler,
                .pImageInfo = &imageInfos.back()
            });
        }
    }

    device.updateDescriptorSets(writes, {});
}

const vk::raii::DescriptorSet&
DescriptorResources::getSet(
    uint32_t frame,
    uint32_t material
) const
{
    if (material >= materialCount) {
        throw std::out_of_range("Invalid material index!");
    }

    return descriptorSets.at(
        frame * materialCount + material
    );
}

}
