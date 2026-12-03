#ifndef INSPECTA_RENDERER_MODEL_HPP
#define INSPECTA_RENDERER_MODEL_HPP

#include <inspecta/renderer/vertex_buffer.hpp>
#include <inspecta/renderer/index_buffer.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class Model {
public:
    Model(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::string& filename
    );

    ~Model() = default;

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    const VertexBuffer& getVertexBuffer() const noexcept;
    const IndexBuffer& getIndexBuffer() const noexcept;

private:
    struct MeshData {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
    };

    static MeshData load(const std::string& filename);

    Model(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        MeshData data
    );

    VertexBuffer vertexBuffer;
    IndexBuffer indexBuffer;
};

}

#endif
