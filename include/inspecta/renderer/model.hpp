#ifndef INSPECTA_RENDERER_MODEL_HPP
#define INSPECTA_RENDERER_MODEL_HPP

#include <inspecta/renderer/vertex_buffer.hpp>
#include <inspecta/renderer/index_buffer.hpp>

#include <cstdint>
#include <string>
#include <vector>

#include <glm/glm.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class Model {
public:
    struct Material {
        std::string name;
        glm::vec3 diffuseColor{1.0f};
        glm::vec3 specularColor{0.0f};
        float shininess{32.0f};
        std::string diffuseTexture;
    };

    struct MaterialGroup {
        uint32_t materialIndex{0};
        uint32_t firstIndex{0};
        uint32_t indexCount{0};
    };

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

    const std::vector<Material>& getMaterials() const noexcept;
    const std::vector<MaterialGroup>& getMaterialGroups() const noexcept;

private:
    struct MeshData {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
        std::vector<Material> materials;
        std::vector<MaterialGroup> groups;
    };

    static MeshData load(const std::string& filename);

    Model(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        MeshData data
    );

    VertexBuffer vertexBuffer;
    IndexBuffer indexBuffer;

    std::vector<Material> materials;
    std::vector<MaterialGroup> materialGroups;
};

}

#endif
