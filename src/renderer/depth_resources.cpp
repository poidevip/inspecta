#include <inspecta/renderer/depth_resources.hpp>

#include <inspecta/core/physical_device.hpp>
#include <inspecta/core/logical_device.hpp>
#include <inspecta/renderer/swapchain.hpp>

#include <array>
#include <stdexcept>

namespace inspecta {

DepthResources::DepthResources(
    const PhysicalDevice& physicalDevice,
    const LogicalDevice& logicalDevice,
    const Swapchain& swapchain
)
{
    const auto& device = logicalDevice.getHandle();

    format = physicalDevice.findDepthFormat();

    const vk::Extent3D extent {
        swapchain.getExtent().width,
        swapchain.getExtent().height,
        1
    };

    const vk::ImageCreateInfo imageInfo {
        .imageType = vk::ImageType::e2D,
        .format = format,
        .extent = extent,
        .mipLevels = 1,
        .arrayLayers = 1,
        .samples = vk::SampleCountFlagBits::e1,
        .tiling = vk::ImageTiling::eOptimal,
        .usage = vk::ImageUsageFlagBits::eDepthStencilAttachment,
        .sharingMode = vk::SharingMode::eExclusive,
        .initialLayout = vk::ImageLayout::eUndefined
    };

    image = vk::raii::Image(device, imageInfo);

    const auto requirements = image.getMemoryRequirements();

    const vk::MemoryAllocateInfo allocationInfo {
        .allocationSize = requirements.size,
        .memoryTypeIndex = physicalDevice.findMemoryType(
            requirements.memoryTypeBits,
            vk::MemoryPropertyFlagBits::eDeviceLocal
        )
    };

    memory = vk::raii::DeviceMemory(device, allocationInfo);

    image.bindMemory(*memory, 0);

    const vk::ImageViewCreateInfo viewInfo {
        .image = *image,
        .viewType = vk::ImageViewType::e2D,
        .format = format,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eDepth,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    imageView = vk::raii::ImageView(device, viewInfo);
}

const vk::raii::Image& DepthResources::getImage() const noexcept
{
    return image;
}

const vk::raii::DeviceMemory& DepthResources::getMemory() const noexcept
{
    return memory;
}

const vk::raii::ImageView& DepthResources::getImageView() const noexcept
{
    return imageView;
}

vk::Format DepthResources::getFormat() const noexcept
{
    return format;
}

}
