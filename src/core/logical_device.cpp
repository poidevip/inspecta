#include <inspecta/core/logical_device.hpp>

#include <inspecta/core/physical_device.hpp>

#include <vector>

namespace inspecta {

namespace {

const std::vector<const char*> requiredExtensions {
    vk::KHRSwapchainExtensionName
};

}

LogicalDevice::LogicalDevice(
    const PhysicalDevice& physicalDevice
)
{
    constexpr float queuePriority = 1.0f;

    const vk::DeviceQueueCreateInfo queueCreateInfo {
        .queueFamilyIndex = physicalDevice.getQueueFamilyIndex(),
        .queueCount = 1,
        .pQueuePriorities = &queuePriority
    };

    vk::PhysicalDeviceFeatures2 features{};
    features.features.samplerAnisotropy = VK_TRUE;

    vk::PhysicalDeviceVulkan13Features features13{};
    features13.synchronization2 = VK_TRUE;
    features13.dynamicRendering = VK_TRUE;

    vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT extendedFeatures{};
    extendedFeatures.extendedDynamicState = VK_TRUE;

    vk::StructureChain<
        vk::PhysicalDeviceFeatures2,
        vk::PhysicalDeviceVulkan13Features,
        vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
    > featureChain{
        features,
        features13,
        extendedFeatures
    };

    const vk::DeviceCreateInfo createInfo {
        .pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCreateInfo,
        .enabledExtensionCount = static_cast<uint32_t>(
            requiredExtensions.size()
        ),
        .ppEnabledExtensionNames = requiredExtensions.data()
    };

    handle = vk::raii::Device(
        physicalDevice.getHandle(),
        createInfo
    );

    queue = vk::raii::Queue(
        handle,
        physicalDevice.getQueueFamilyIndex(),
        0
    );
}

const vk::raii::Device& LogicalDevice::getHandle() const noexcept
{
    return handle;
}

const vk::raii::Queue& LogicalDevice::getQueue() const noexcept
{
    return queue;
}

void LogicalDevice::waitIdle() const
{
    handle.waitIdle();
}

}
