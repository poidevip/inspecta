#include <inspecta/renderer/uniform_buffer.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

namespace inspecta {

UniformBuffer::UniformBuffer(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice
)
    : buffer(
        logicalDevice,
        physicalDevice,
        sizeof(UniformBufferObject),
        vk::BufferUsageFlagBits::eUniformBuffer
    )
{
}

void UniformBuffer::update(const UniformBufferObject& ubo)
{
    buffer.upload(&ubo, sizeof(ubo));
}

const vk::raii::Buffer& UniformBuffer::getHandle() const noexcept
{
    return buffer.getHandle();
}

}
