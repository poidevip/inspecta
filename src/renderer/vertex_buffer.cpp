#include <inspecta/renderer/vertex_buffer.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

#include <stdexcept>

namespace inspecta {

VertexBuffer::VertexBuffer(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    const std::vector<Vertex>& vertices
)
    : buffer(
        logicalDevice,
        physicalDevice,
        sizeof(Vertex) * vertices.size(),
        vk::BufferUsageFlagBits::eVertexBuffer
    ),
    vertexCount(static_cast<uint32_t>(vertices.size()))
{
    if (vertices.empty()) {
        throw std::runtime_error("Vertex data is empty!");
    }

    buffer.upload(
        vertices.data(),
        sizeof(Vertex) * vertices.size()
    );
}

const vk::raii::Buffer& VertexBuffer::getHandle() const noexcept
{
    return buffer.getHandle();
}

uint32_t VertexBuffer::getVertexCount() const noexcept
{
    return vertexCount;
}

}