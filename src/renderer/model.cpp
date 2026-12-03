#include <inspecta/renderer/model.hpp>

#include <tiny_obj_loader.h>
#include <glm/geometric.hpp>

#include <stdexcept>
#include <limits>
#include <utility>

namespace inspecta {

Model::MeshData Model::load(const std::string& filename)
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;

    std::string warning;
    std::string error;

    if (!tinyobj::LoadObj(
        &attrib,
        &shapes,
        &materials,
        &warning,
        &error,
        filename.c_str(),
        nullptr,
        true
    )) {
        throw std::runtime_error(
            "Failed to load model: " + error
        );
    }

    MeshData data;

    
    for (const auto& shape : shapes) {
        for (size_t face = 0;
            face < shape.mesh.indices.size();
            face += 3)
        {
            const auto& i0 = shape.mesh.indices[face];
            const auto& i1 = shape.mesh.indices[face + 1];
            const auto& i2 = shape.mesh.indices[face + 2];

            auto getPosition = [&](const tinyobj::index_t& index) {
                if (index.vertex_index < 0 ||
                    static_cast<size_t>(index.vertex_index) * 3 + 2 >=
                        attrib.vertices.size())
                {
                    throw std::runtime_error("Invalid model vertex index!");
                }

                const size_t offset =
                    static_cast<size_t>(index.vertex_index) * 3;

                return glm::vec3(
                    attrib.vertices[offset],
                    attrib.vertices[offset + 1],
                    attrib.vertices[offset + 2]
                );
            };

            const glm::vec3 p0 = getPosition(i0);
            const glm::vec3 p1 = getPosition(i1);
            const glm::vec3 p2 = getPosition(i2);

            const glm::vec3 faceNormal =
                glm::normalize(glm::cross(p1 - p0, p2 - p0));

            const tinyobj::index_t indices[] = {i0, i1, i2};

            for (const auto& index : indices) {
                Vertex vertex{};

                vertex.position = getPosition(index);
                vertex.color = {1.0f, 1.0f, 1.0f};

                vertex.normal = faceNormal;

                if (index.normal_index >= 0) {
                    const size_t offset =
                        static_cast<size_t>(index.normal_index) * 3;

                    if (offset + 2 >= attrib.normals.size()) {
                        throw std::runtime_error(
                            "Invalid model normal index!"
                        );
                    }

                    vertex.normal = glm::normalize(glm::vec3(
                        attrib.normals[offset],
                        attrib.normals[offset + 1],
                        attrib.normals[offset + 2]
                    ));
                }

                if (index.texcoord_index >= 0) {
                    const size_t offset =
                        static_cast<size_t>(index.texcoord_index) * 2;

                    if (offset + 1 >= attrib.texcoords.size()) {
                        throw std::runtime_error(
                            "Invalid model texture coordinate!"
                        );
                    }

                    vertex.texCoord = {
                        attrib.texcoords[offset],
                        1.0f - attrib.texcoords[offset + 1]
                    };
                }

                if (data.indices.size() >=
                    std::numeric_limits<uint32_t>::max())
                {
                    throw std::runtime_error(
                        "Model has too many indices!"
                    );
                }

                data.indices.push_back(
                    static_cast<uint32_t>(data.vertices.size())
                );

                data.vertices.push_back(vertex);
            }
        }
    }


    if (data.vertices.empty()) {
        throw std::runtime_error("Model contains no vertices!");
    }

    return data;
}

Model::Model(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    const std::string& filename
)
    : Model(
        logicalDevice,
        physicalDevice,
        load(filename)
    )
{
}

Model::Model(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    MeshData data
)
    : vertexBuffer(
        logicalDevice,
        physicalDevice,
        data.vertices
    ),
    indexBuffer(
        logicalDevice,
        physicalDevice,
        data.indices
    )
{
}

const VertexBuffer& Model::getVertexBuffer() const noexcept
{
    return vertexBuffer;
}

const IndexBuffer& Model::getIndexBuffer() const noexcept
{
    return indexBuffer;
}

}
