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
    const Texture& texture
)
{
    if (uniformBuffers.empty()) {
        throw std::runtime_error(
            "No uniform buffers provided!"
        );
    }

    const auto& device = logicalDevice.getHandle();

    const uint32_t count =
        static_cast<uint32_t>(uniformBuffers.size());

    // Descriptor pool

    const std::array poolSizes{
        vk::DescriptorPoolSize{
            .type = vk::DescriptorType::eUniformBuffer,
            .descriptorCount = count
        },
        vk::DescriptorPoolSize{
            .type = vk::DescriptorType::eCombinedImageSampler,
            .descriptorCount = count
        }
    };

    const vk::DescriptorPoolCreateInfo poolInfo{
        .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
        .maxSets = count,
        .poolSizeCount =
            static_cast<uint32_t>(poolSizes.size()),
        .pPoolSizes = poolSizes.data()
    };

    pool = vk::raii::DescriptorPool(device, poolInfo);

    // Allocate descriptor sets

    std::vector<vk::DescriptorSetLayout> layouts(
        count,
        *pipeline.getDescriptorSetLayout()
    );

    const vk::DescriptorSetAllocateInfo allocationInfo{
        .descriptorPool = *pool,
        .descriptorSetCount = count,
        .pSetLayouts = layouts.data()
    };

    descriptorSets = device.allocateDescriptorSets(
        allocationInfo
    );

    // Descriptor information

    std::vector<vk::DescriptorBufferInfo> bufferInfos;
    std::vector<vk::DescriptorImageInfo> imageInfos;
    std::vector<vk::WriteDescriptorSet> writes;

    bufferInfos.reserve(count);
    imageInfos.reserve(count);
    writes.reserve(count * 2);

    for (uint32_t i = 0; i < count; ++i) {
        if (!uniformBuffers[i]) {
            throw std::runtime_error(
                "Invalid uniform buffer!"
            );
        }

        bufferInfos.emplace_back(
            vk::DescriptorBufferInfo{
                .buffer = *uniformBuffers[i]->getHandle(),
                .offset = 0,
                .range = sizeof(UniformBufferObject)
            }
        );

        imageInfos.emplace_back(
            vk::DescriptorImageInfo{
                .sampler = *texture.getSampler(),
                .imageView = *texture.getImageView(),
                .imageLayout =
                    vk::ImageLayout::eShaderReadOnlyOptimal
            }
        );

        writes.emplace_back(
            vk::WriteDescriptorSet{
                .dstSet = *descriptorSets[i],
                .dstBinding = 0,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType =
                    vk::DescriptorType::eUniformBuffer,
                .pBufferInfo = &bufferInfos.back()
            }
        );

        writes.emplace_back(
            vk::WriteDescriptorSet{
                .dstSet = *descriptorSets[i],
                .dstBinding = 1,
                .dstArrayElement = 0,
                .descriptorCount = 1,
                .descriptorType =
                    vk::DescriptorType::eCombinedImageSampler,
                .pImageInfo = &imageInfos.back()
            }
        );
    }

    device.updateDescriptorSets(writes, {});
}

const vk::raii::DescriptorSet&
DescriptorResources::getSet(uint32_t frame) const
{
    return descriptorSets.at(frame);
}

}
