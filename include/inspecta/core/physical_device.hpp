#ifndef INSPECTA_CORE_PHYSICAL_DEVICE_HPP
#define INSPECTA_CORE_PHYSICAL_DEVICE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <vector>

namespace inspecta {

class Instance;
class Surface;

class PhysicalDevice {
    public:

    PhysicalDevice(
        const Instance& instance,
        const Surface& surface
    );

    ~PhysicalDevice() = default;

    PhysicalDevice(const PhysicalDevice&) = delete;
    PhysicalDevice& operator=(const PhysicalDevice&) = delete;

    const vk::raii::PhysicalDevice& getHandle() const noexcept;

    uint32_t getQueueFamilyIndex() const noexcept;

    vk::SampleCountFlagBits getMaxUsableSampleCount() const;

    uint32_t findMemoryType(
        uint32_t typeFilter,
        vk::MemoryPropertyFlags properties
    ) const;

    vk::Format findSupportedFormat(
        const std::vector<vk::Format>& candidates,
        vk::ImageTiling tiling,
        vk::FormatFeatureFlags features
    ) const;

    vk::Format findDepthFormat() const;

    private:

    bool isSuitable(
        const vk::raii::PhysicalDevice& device,
        const Surface& surface
    ) const;

    uint32_t findQueueFamily(
        const vk::raii::PhysicalDevice& device,
        const Surface& surface
    ) const;

    bool supportsRequiredExtensions(
        const vk::raii::PhysicalDevice& device
    ) const;

    bool supportsRequiredFeatures(
        const vk::raii::PhysicalDevice& device
    ) const;

    vk::raii::PhysicalDevice handle {nullptr};

    uint32_t queueFamilyIndex {~0u};
};

}

#endif // INSPECTA_CORE_PHYSICAL_DEVICE_HPP
