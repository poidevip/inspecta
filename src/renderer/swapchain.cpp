#include <inspecta/renderer/swapchain.hpp>

#include <inspecta/core/physical_device.hpp>
#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/surface.hpp>
#include <inspecta/window.hpp>

#include <GLFW/glfw3.h>

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace inspecta {

Swapchain::Swapchain(
    const PhysicalDevice& physicalDevice,
    const LogicalDevice& logicalDevice,
    const Surface& surface,
    const Window& window
)
{
    const auto& device = physicalDevice.getHandle();
    const auto& logical = logicalDevice.getHandle();

    const auto capabilities =
        device.getSurfaceCapabilitiesKHR(*surface.getHandle());

    const auto formats =
        device.getSurfaceFormatsKHR(*surface.getHandle());

    const auto presentModes =
        device.getSurfacePresentModesKHR(*surface.getHandle());

    if (formats.empty() || presentModes.empty()) {
        throw std::runtime_error(
            "Swapchain surface has no supported formats or present modes!"
        );
    }

    const auto surfaceFormat = chooseSurfaceFormat(formats);
    const auto presentMode = choosePresentMode(presentModes);

    extent = chooseExtent(capabilities, window);
    imageFormat = surfaceFormat.format;

    uint32_t imageCount = capabilities.minImageCount + 1;

    if (capabilities.maxImageCount > 0) {
        imageCount = std::min(
            imageCount,
            capabilities.maxImageCount
        );
    }

    vk::CompositeAlphaFlagBitsKHR compositeAlpha =
        vk::CompositeAlphaFlagBitsKHR::eOpaque;

    if (!(capabilities.supportedCompositeAlpha & compositeAlpha)) {
        constexpr vk::CompositeAlphaFlagBitsKHR options[] = {
            vk::CompositeAlphaFlagBitsKHR::ePreMultiplied,
            vk::CompositeAlphaFlagBitsKHR::ePostMultiplied,
            vk::CompositeAlphaFlagBitsKHR::eInherit
        };

        bool found = false;

        for (const auto option : options) {
            if (capabilities.supportedCompositeAlpha & option) {
                compositeAlpha = option;
                found = true;
                break;
            }
        }

        if (!found) {
            throw std::runtime_error(
                "No supported composite alpha mode!"
            );
        }
    }

    vk::SwapchainCreateInfoKHR createInfo{};
    createInfo.surface = *surface.getHandle();
    createInfo.minImageCount = imageCount;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = vk::ImageUsageFlagBits::eColorAttachment;
    createInfo.imageSharingMode = vk::SharingMode::eExclusive;
    createInfo.preTransform = capabilities.currentTransform;
    createInfo.compositeAlpha = compositeAlpha;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;

    handle = vk::raii::SwapchainKHR(logical, createInfo);

    images = handle.getImages();

    imageViews.reserve(images.size());

    for (const auto image : images) {
        vk::ImageViewCreateInfo viewInfo{};

        viewInfo.image = image;
        viewInfo.viewType = vk::ImageViewType::e2D;
        viewInfo.format = imageFormat;
        viewInfo.components = vk::ComponentMapping{};
        viewInfo.subresourceRange.aspectMask =
            vk::ImageAspectFlagBits::eColor;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        imageViews.emplace_back(logical, viewInfo);
    }
}

vk::SurfaceFormatKHR Swapchain::chooseSurfaceFormat(
    const std::vector<vk::SurfaceFormatKHR>& formats
) const
{
    for (const auto& format : formats) {
        if (format.format == vk::Format::eB8G8R8A8Srgb &&
            format.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear)
        {
            return format;
        }
    }

    return formats.front();
}

vk::PresentModeKHR Swapchain::choosePresentMode(
    const std::vector<vk::PresentModeKHR>& modes
) const
{
    for (const auto mode : modes) {
        if (mode == vk::PresentModeKHR::eMailbox) {
            return mode;
        }
    }

    return vk::PresentModeKHR::eFifo;
}

vk::Extent2D Swapchain::chooseExtent(
    const vk::SurfaceCapabilitiesKHR& capabilities,
    const Window& window
) const
{
    if (capabilities.currentExtent.width !=
        std::numeric_limits<uint32_t>::max())
    {
        return capabilities.currentExtent;
    }

    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(
        window.getHandle(),
        &width,
        &height
    );

    vk::Extent2D result{};

    result.width = std::clamp(
        static_cast<uint32_t>(std::max(width, 0)),
        capabilities.minImageExtent.width,
        capabilities.maxImageExtent.width
    );

    result.height = std::clamp(
        static_cast<uint32_t>(std::max(height, 0)),
        capabilities.minImageExtent.height,
        capabilities.maxImageExtent.height
    );

    return result;
}

const vk::raii::SwapchainKHR& Swapchain::getHandle() const noexcept
{
    return handle;
}

const std::vector<vk::Image>& Swapchain::getImages() const noexcept
{
    return images;
}

const std::vector<vk::raii::ImageView>&
Swapchain::getImageViews() const noexcept
{
    return imageViews;
}

vk::Format Swapchain::getImageFormat() const noexcept
{
    return imageFormat;
}

vk::Extent2D Swapchain::getExtent() const noexcept
{
    return extent;
}

}
