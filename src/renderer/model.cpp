#include <inspecta/renderer/model.hpp>

#include <tiny_obj_loader.h>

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
        for (const auto& index : shape.mesh.indices) {
            if (index.vertex_index < 0 ||
                static_cast<size_t>(index.vertex_index) * 3 + 2 >=
                    attrib.vertices.size()) {
                throw std::runtime_error(
                    "Invalid model vertex index!"
                );
            }

            Vertex vertex{};

            const size_t vertexOffset =
                static_cast<size_t>(index.vertex_index) * 3;

            vertex.position = {
                attrib.vertices[vertexOffset],
                attrib.vertices[vertexOffset + 1],
                attrib.vertices[vertexOffset + 2]
            };

            vertex.color = {1.0f, 1.0f, 1.0f};

            if (index.texcoord_index >= 0) {
                const size_t texOffset =
                    static_cast<size_t>(index.texcoord_index) * 2;

                if (texOffset + 1 >= attrib.texcoords.size()) {
                    throw std::runtime_error(
                        "Invalid model texture coordinate!"
                    );
                }

                vertex.texCoord = {
                    attrib.texcoords[texOffset],
                    1.0f - attrib.texcoords[texOffset + 1]
                };
            }

            if (data.indices.size() >=
                std::numeric_limits<uint32_t>::max()) {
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
