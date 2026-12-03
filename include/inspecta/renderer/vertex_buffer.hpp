#ifndef INSPECTA_RENDERER_VERTEX_BUFFER_HPP
#define INSPECTA_RENDERER_VERTEX_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>
#include <inspecta/renderer/vertex.hpp>

#include <vector>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class VertexBuffer {
public:
    VertexBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::vector<Vertex>& vertices
    );

    ~VertexBuffer() = default;

    VertexBuffer(const VertexBuffer&) = delete;
    VertexBuffer& operator=(const VertexBuffer&) = delete;

    const vk::raii::Buffer& getHandle() const noexcept;

    uint32_t getVertexCount() const noexcept;

private:
    Buffer buffer;
    uint32_t vertexCount {};
};

}

#endif // INSPECTA_RENDERER_VERTEX_BUFFER_HPP