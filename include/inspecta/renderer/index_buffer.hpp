#ifndef INSPECTA_RENDERER_INDEX_BUFFER_HPP
#define INSPECTA_RENDERER_INDEX_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>

#include <vector>
#include <cstdint>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class IndexBuffer {
public:
    IndexBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::vector<uint32_t>& indices
    );

    ~IndexBuffer() = default;

    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer& operator=(const IndexBuffer&) = delete;

    const vk::raii::Buffer& getHandle() const noexcept;

    uint32_t getIndexCount() const noexcept;

private:
    Buffer buffer;
    uint32_t indexCount {};
};

}

#endif // INSPECTA_RENDERER_INDEX_BUFFER_HPP