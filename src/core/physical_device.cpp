#include <inspecta/core/physical_device.hpp>

#include <inspecta/core/instance.hpp>
#include <inspecta/core/surface.hpp>

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>
#include <ranges>

namespace inspecta {

namespace {

const std::vector<const char*> requiredExtensions {
    vk::KHRSwapchainExtensionName
};

}


PhysicalDevice::PhysicalDevice(
    const Instance& instance,
    const Surface& surface
)
{
    auto devices = instance.getHandle().enumeratePhysicalDevices();

    for (auto& device : devices) {
        if (!isSuitable(device, surface)) {
            continue;
        }

        queueFamilyIndex = findQueueFamily(device, surface);
        handle = std::move(device);

        break;
    }

    if (queueFamilyIndex == ~0u) {
        throw std::runtime_error(
            "Failed to find a suitable GPU!"
        );
    }
}


const vk::raii::PhysicalDevice& PhysicalDevice::getHandle() const noexcept
{
    return handle;
}

uint32_t PhysicalDevice::getQueueFamilyIndex() const noexcept
{
    return queueFamilyIndex;
}

bool PhysicalDevice::isSuitable(
    const vk::raii::PhysicalDevice& device,
    const Surface& surface
) const
{
    const auto properties = device.getProperties();

    if (properties.apiVersion < VK_API_VERSION_1_3) {
        return false;
    }

    if (findQueueFamily(device, surface) == ~0u) {
        return false;
    }

    if (!supportsRequiredExtensions(device)) {
        return false;
    }

    if (!supportsRequiredFeatures(device)) {
        return false;
    }

    return true;
}

uint32_t PhysicalDevice::findQueueFamily(
    const vk::raii::PhysicalDevice& device,
    const Surface& surface
) const
{
    const auto queueFamilies = device.getQueueFamilyProperties();

    for (uint32_t i = 0; i < queueFamilies.size(); ++i) {
        const bool supportsGraphics =
            static_cast<bool>(
                queueFamilies[i].queueFlags &
                vk::QueueFlagBits::eGraphics
            );

        const bool supportsPresentation =
            device.getSurfaceSupportKHR(
                i,
                *surface.getHandle()
            );

        if (supportsGraphics && supportsPresentation) {
            return i;
        }
    }

    return ~0u;
}

bool PhysicalDevice::supportsRequiredExtensions(
    const vk::raii::PhysicalDevice& device
) const
{
    const auto availableExtensions =
        device.enumerateDeviceExtensionProperties();

    return std::ranges::all_of(
        requiredExtensions,
        [&availableExtensions](const char* requiredExtension) {
            return std::ranges::any_of(
                availableExtensions,
                [requiredExtension](const auto& extension) {
                    return std::strcmp(
                        extension.extensionName,
                        requiredExtension
                    ) == 0;
                }
            );
        }
    );
}

bool PhysicalDevice::supportsRequiredFeatures(
    const vk::raii::PhysicalDevice& device
) const
{
    const auto features = device.getFeatures2<
        vk::PhysicalDeviceFeatures2,
        vk::PhysicalDeviceVulkan13Features
    >();

    const auto& baseFeatures =
        features.get<vk::PhysicalDeviceFeatures2>().features;

    const auto& vulkan13Features =
        features.get<vk::PhysicalDeviceVulkan13Features>();

    return baseFeatures.samplerAnisotropy &&
           vulkan13Features.dynamicRendering &&
           vulkan13Features.synchronization2;
}

vk::SampleCountFlagBits PhysicalDevice::getMaxUsableSampleCount() const
{
    const auto properties = handle.getProperties();

    const auto counts =
        properties.limits.framebufferColorSampleCounts &
        properties.limits.framebufferDepthSampleCounts;

    if (counts & vk::SampleCountFlagBits::e64) {
        return vk::SampleCountFlagBits::e64;
    }

    if (counts & vk::SampleCountFlagBits::e32) {
        return vk::SampleCountFlagBits::e32;
    }

    if (counts & vk::SampleCountFlagBits::e16) {
        return vk::SampleCountFlagBits::e16;
    }

    if (counts & vk::SampleCountFlagBits::e8) {
        return vk::SampleCountFlagBits::e8;
    }

    if (counts & vk::SampleCountFlagBits::e4) {
        return vk::SampleCountFlagBits::e4;
    }

    if (counts & vk::SampleCountFlagBits::e2) {
        return vk::SampleCountFlagBits::e2;
    }

    return vk::SampleCountFlagBits::e1;
}

uint32_t PhysicalDevice::findMemoryType(
    uint32_t typeFilter,
    vk::MemoryPropertyFlags properties
) const
{
    const auto memoryProperties =
        handle.getMemoryProperties();

    for (uint32_t i = 0;
         i < memoryProperties.memoryTypeCount;
         ++i)
    {
        const bool typeAvailable = typeFilter & (1u << i);

        const bool propertiesMatch =
            (memoryProperties.memoryTypes[i].propertyFlags &
             properties) == properties;

        if (typeAvailable && propertiesMatch) {
            return i;
        }
    }

    throw std::runtime_error(
        "Failed to find suitable memory type!"
    );
}

vk::Format PhysicalDevice::findSupportedFormat(
    const std::vector<vk::Format>& candidates,
    vk::ImageTiling tiling,
    vk::FormatFeatureFlags features
) const
{
    for (const auto format : candidates) {
        const auto properties = handle.getFormatProperties(format);

        if (tiling == vk::ImageTiling::eLinear &&
            (properties.linearTilingFeatures & features) == features)
        {
            return format;
        }

        if (tiling == vk::ImageTiling::eOptimal &&
            (properties.optimalTilingFeatures & features) == features)
        {
            return format;
        }
    }

    throw std::runtime_error(
        "Failed to find supported format!"
    );
}

vk::Format PhysicalDevice::findDepthFormat() const
{
    return findSupportedFormat(
        {
            vk::Format::eD32Sfloat,
            vk::Format::eD32SfloatS8Uint,
            vk::Format::eD24UnormS8Uint
        },
        vk::ImageTiling::eOptimal,
        vk::FormatFeatureFlagBits::eDepthStencilAttachment
    );
}

}
