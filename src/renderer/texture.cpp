
#include <inspecta/renderer/texture.hpp>

#include <inspecta/renderer/buffer.hpp>
#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <cstring>
#include <stdexcept>
#include <array>

namespace inspecta {

Texture::Texture(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    const std::string& filename
)
{
    const auto& device = logicalDevice.getHandle();

    int width = 0;
    int height = 0;
    int channels = 0;

    stbi_uc* pixels = stbi_load(
        filename.c_str(),
        &width,
        &height,
        &channels,
        STBI_rgb_alpha
    );

    if (!pixels) {
        throw std::runtime_error(
            "Failed to load texture: " + filename
        );
    }

    const vk::DeviceSize imageSize =
        static_cast<vk::DeviceSize>(width) *
        static_cast<vk::DeviceSize>(height) * 4;

    Buffer stagingBuffer(
        logicalDevice,
        physicalDevice,
        imageSize,
        vk::BufferUsageFlagBits::eTransferSrc
    );

    stagingBuffer.upload(pixels, imageSize);

    stbi_image_free(pixels);

    // Image creation

    const vk::ImageCreateInfo imageInfo{
        .imageType = vk::ImageType::e2D,
        .format = vk::Format::eR8G8B8A8Srgb,
        .extent = {
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height),
            1
        },
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = vk::SampleCountFlagBits::e1,
        .tiling = vk::ImageTiling::eOptimal,
        .usage =
            vk::ImageUsageFlagBits::eTransferDst |
            vk::ImageUsageFlagBits::eSampled,
        .sharingMode = vk::SharingMode::eExclusive,
        .initialLayout = vk::ImageLayout::eUndefined
    };

    image = vk::raii::Image(device, imageInfo);

    const auto requirements = image.getMemoryRequirements();

    const vk::MemoryAllocateInfo allocationInfo{
        .allocationSize = requirements.size,
        .memoryTypeIndex = physicalDevice.findMemoryType(
            requirements.memoryTypeBits,
            vk::MemoryPropertyFlagBits::eDeviceLocal
        )
    };

    memory = vk::raii::DeviceMemory(device, allocationInfo);
    image.bindMemory(memory, 0);

    // One-time command buffer

    const vk::CommandPoolCreateInfo poolInfo{
        .flags = vk::CommandPoolCreateFlagBits::eTransient,
        .queueFamilyIndex = physicalDevice.getQueueFamilyIndex()
    };

    vk::raii::CommandPool pool(device, poolInfo);

    const vk::CommandBufferAllocateInfo commandAllocation{
        .commandPool = *pool,
        .level = vk::CommandBufferLevel::ePrimary,
        .commandBufferCount = 1
    };

    auto commandBuffers = device.allocateCommandBuffers(
        commandAllocation
    );

    auto& commandBuffer = commandBuffers.front();

    commandBuffer.begin({
        .flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit
    });

    const vk::ImageMemoryBarrier2 toTransfer{
        .srcStageMask = vk::PipelineStageFlagBits2::eNone,
        .srcAccessMask = {},
        .dstStageMask = vk::PipelineStageFlagBits2::eCopy,
        .dstAccessMask = vk::AccessFlagBits2::eTransferWrite,
        .oldLayout = vk::ImageLayout::eUndefined,
        .newLayout = vk::ImageLayout::eTransferDstOptimal,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = *image,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    const vk::DependencyInfo transferDependency{
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &toTransfer
    };

    commandBuffer.pipelineBarrier2(transferDependency);

    const vk::BufferImageCopy copyRegion{
        .imageSubresource = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .mipLevel = 0,
            .baseArrayLayer = 0,
            .layerCount = 1
        },
        .imageExtent = {
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height),
            1
        }
    };

    commandBuffer.copyBufferToImage(
        *stagingBuffer.getHandle(),
        *image,
        vk::ImageLayout::eTransferDstOptimal,
        copyRegion
    );

    const vk::ImageMemoryBarrier2 toShader{
        .srcStageMask = vk::PipelineStageFlagBits2::eCopy,
        .srcAccessMask = vk::AccessFlagBits2::eTransferWrite,
        .dstStageMask = vk::PipelineStageFlagBits2::eFragmentShader,
        .dstAccessMask = vk::AccessFlagBits2::eShaderSampledRead,
        .oldLayout = vk::ImageLayout::eTransferDstOptimal,
        .newLayout = vk::ImageLayout::eShaderReadOnlyOptimal,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = *image,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    const vk::DependencyInfo shaderDependency{
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &toShader
    };

    commandBuffer.pipelineBarrier2(shaderDependency);

    commandBuffer.end();

    const vk::CommandBufferSubmitInfo commandInfo{
        .commandBuffer = *commandBuffer
    };

    const vk::SubmitInfo2 submitInfo{
        .commandBufferInfoCount = 1,
        .pCommandBufferInfos = &commandInfo
    };

    logicalDevice.getQueue().submit2(submitInfo, nullptr);

    device.waitIdle();

    // Image view

    const vk::ImageViewCreateInfo viewInfo{
        .image = *image,
        .viewType = vk::ImageViewType::e2D,
        .format = vk::Format::eR8G8B8A8Srgb,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    imageView = vk::raii::ImageView(device, viewInfo);

    // Sampler

    const vk::SamplerCreateInfo samplerInfo{
        .magFilter = vk::Filter::eLinear,
        .minFilter = vk::Filter::eLinear,
        .mipmapMode = vk::SamplerMipmapMode::eLinear,
        .addressModeU = vk::SamplerAddressMode::eRepeat,
        .addressModeV = vk::SamplerAddressMode::eRepeat,
        .addressModeW = vk::SamplerAddressMode::eRepeat,
        .mipLodBias = 0.0f,
        .anisotropyEnable = vk::False,
        .maxAnisotropy = 1.0f,
        .compareEnable = vk::False,
        .minLod = 0.0f,
        .maxLod = 0.0f,
        .borderColor = vk::BorderColor::eIntOpaqueBlack
    };

    sampler = vk::raii::Sampler(device, samplerInfo);
}

const vk::raii::ImageView& Texture::getImageView() const noexcept
{
    return imageView;
}

const vk::raii::Sampler& Texture::getSampler() const noexcept
{
    return sampler;
}

}
