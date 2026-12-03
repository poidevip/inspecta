#include <inspecta/renderer/buffer.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

#include <cstring>
#include <stdexcept>

namespace inspecta {

Buffer::Buffer(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    vk::DeviceSize size,
    vk::BufferUsageFlags usage
)
    : size(size)
{
    const auto& device = logicalDevice.getHandle();

    const vk::BufferCreateInfo bufferInfo{
        .size = size,
        .usage = usage,
        .sharingMode = vk::SharingMode::eExclusive
    };

    handle = vk::raii::Buffer(device, bufferInfo);

    const auto requirements = handle.getMemoryRequirements();

    const vk::MemoryAllocateInfo allocationInfo{
        .allocationSize = requirements.size,
        .memoryTypeIndex = physicalDevice.findMemoryType(
            requirements.memoryTypeBits,
            vk::MemoryPropertyFlagBits::eHostVisible |
            vk::MemoryPropertyFlagBits::eHostCoherent
        )
    };

    memory = vk::raii::DeviceMemory(
        device,
        allocationInfo
    );

    handle.bindMemory(memory, 0);
}

void Buffer::upload(
    const void* data,
    vk::DeviceSize uploadSize
)
{
    if (!data || uploadSize > size) {
        throw std::runtime_error("Invalid buffer upload!");
    }

    void* mapped = memory.mapMemory(0, uploadSize);

    std::memcpy(
        mapped,
        data,
        static_cast<size_t>(uploadSize)
    );

    memory.unmapMemory();
}

const vk::raii::Buffer& Buffer::getHandle() const noexcept
{
    return handle;
}

}