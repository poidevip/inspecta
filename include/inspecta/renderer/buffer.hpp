#ifndef INSPECTA_RENDERER_BUFFER_HPP
#define INSPECTA_RENDERER_BUFFER_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class Buffer {
public:
    Buffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        vk::DeviceSize size,
        vk::BufferUsageFlags usage
    );

    ~Buffer() = default;

    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    void upload(const void* data, vk::DeviceSize size);

    const vk::raii::Buffer& getHandle() const noexcept;

private:
    vk::raii::DeviceMemory memory {nullptr};
    vk::raii::Buffer handle {nullptr};
    vk::DeviceSize size {};
};

}

#endif // INSPECTA_RENDERER_BUFFER_HPP