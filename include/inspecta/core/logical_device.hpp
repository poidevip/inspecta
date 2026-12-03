#ifndef INSPECTA_CORE_LOGICAL_DEVICE_HPP
#define INSPECTA_CORE_LOGICAL_DEVICE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class PhysicalDevice;

class LogicalDevice {
    public:

    explicit LogicalDevice(const PhysicalDevice& physicalDevice);
    ~LogicalDevice() = default;

    LogicalDevice(const LogicalDevice&) = delete;
    LogicalDevice& operator=(const LogicalDevice&) = delete;

    const vk::raii::Device& getHandle() const noexcept;
    const vk::raii::Queue& getQueue() const noexcept;

    void waitIdle() const;

    private:

    vk::raii::Device handle {nullptr};
    vk::raii::Queue queue {nullptr};
};

}

#endif // INSPECTA_CORE_LOGICAL_DEVICE_HPP
