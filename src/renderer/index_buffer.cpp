#include <inspecta/renderer/index_buffer.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

#include <stdexcept>

namespace inspecta {

IndexBuffer::IndexBuffer(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    const std::vector<uint32_t>& indices
)
    : buffer(
        logicalDevice,
        physicalDevice,
        sizeof(uint32_t) * indices.size(),
        vk::BufferUsageFlagBits::eIndexBuffer
    ),
    indexCount(static_cast<uint32_t>(indices.size()))
{
    if (indices.empty()) {
        throw std::runtime_error("Index data is empty!");
    }

    buffer.upload(
        indices.data(),
        sizeof(uint32_t) * indices.size()
    );
}

const vk::raii::Buffer& IndexBuffer::getHandle() const noexcept
{
    return buffer.getHandle();
}

uint32_t IndexBuffer::getIndexCount() const noexcept
{
    return indexCount;
}

}