#include <inspecta/renderer/model.hpp>

#include <tiny_obj_loader.h>

#include <glm/geometric.hpp>

#include <filesystem>
#include <limits>
#include <stdexcept>
#include <unordered_map>

namespace inspecta {

Model::MeshData Model::load(const std::string& filename)
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> sourceMaterials;

    std::string warning;
    std::string error;

    const std::filesystem::path modelPath(filename);
    const std::string baseDirectory =
        modelPath.parent_path().string();

    if (!tinyobj::LoadObj(
        &attrib,
        &shapes,
        &sourceMaterials,
        &warning,
        &error,
        filename.c_str(),
        baseDirectory.empty() ? nullptr : baseDirectory.c_str(),
        true
    )) {
        throw std::runtime_error(
            "Failed to load model: " + error
        );
    }

    MeshData data;

    // Materials

    for (const auto& source : sourceMaterials) {
        Material material;

        material.name = source.name;

        material.diffuseColor = {
            source.diffuse[0],
            source.diffuse[1],
            source.diffuse[2]
        };

        material.specularColor = {
            source.specular[0],
            source.specular[1],
            source.specular[2]
        };

        material.shininess = source.shininess;

        if (!source.diffuse_texname.empty()) {
            material.diffuseTexture =
                (modelPath.parent_path() /
                 source.diffuse_texname).lexically_normal().string();
        }

        data.materials.push_back(std::move(material));
    }

    // Default material for faces without an assigned material.

    const uint32_t defaultMaterial =
        static_cast<uint32_t>(data.materials.size());

    data.materials.push_back(Material{
        .name = "default"
    });

    std::unordered_map<int, uint32_t> materialGroups;

    // Geometry

    for (const auto& shape : shapes) {
        size_t indexOffset = 0;

        for (size_t face = 0;
             face < shape.mesh.num_face_vertices.size();
             ++face)
        {
            const size_t faceVertexCount =
                shape.mesh.num_face_vertices[face];

            const int sourceMaterial =
                shape.mesh.material_ids[face];

            const uint32_t materialIndex =
                sourceMaterial >= 0 &&
                static_cast<size_t>(sourceMaterial) <
                    sourceMaterials.size()
                ? static_cast<uint32_t>(sourceMaterial)
                : defaultMaterial;

            auto [it, inserted] =
                materialGroups.try_emplace(
                    static_cast<int>(materialIndex),
                    static_cast<uint32_t>(data.groups.size())
                );

            if (inserted) {
                data.groups.push_back(MaterialGroup{
                    .materialIndex = materialIndex,
                    .firstIndex = static_cast<uint32_t>(
                        data.indices.size()
                    ),
                    .indexCount = 0
                });
            }

            MaterialGroup& group = data.groups[it->second];

            if (faceVertexCount < 3) {
                indexOffset += faceVertexCount;
                continue;
            }

            // Triangulated OBJ faces.

            for (size_t triangle = 1;
                 triangle + 1 < faceVertexCount;
                 ++triangle)
            {
                const tinyobj::index_t triangleIndices[] = {
                    shape.mesh.indices[indexOffset],
                    shape.mesh.indices[indexOffset + triangle],
                    shape.mesh.indices[indexOffset + triangle + 1]
                };

                const auto getPosition =
                    [&](const tinyobj::index_t& index)
                {
                    if (index.vertex_index < 0) {
                        throw std::runtime_error(
                            "Invalid model vertex index!"
                        );
                    }

                    const size_t offset =
                        static_cast<size_t>(
                            index.vertex_index
                        ) * 3;

                    if (offset + 2 >= attrib.vertices.size()) {
                        throw std::runtime_error(
                            "Invalid model vertex index!"
                        );
                    }

                    return glm::vec3(
                        attrib.vertices[offset],
                        attrib.vertices[offset + 1],
                        attrib.vertices[offset + 2]
                    );
                };

                const glm::vec3 p0 =
                    getPosition(triangleIndices[0]);

                const glm::vec3 p1 =
                    getPosition(triangleIndices[1]);

                const glm::vec3 p2 =
                    getPosition(triangleIndices[2]);

                const glm::vec3 crossProduct =
                    glm::cross(p1 - p0, p2 - p0);

                const glm::vec3 faceNormal =
                    glm::length(crossProduct) > 0.000001f
                    ? glm::normalize(crossProduct)
                    : glm::vec3(0.0f, 0.0f, 1.0f);

                for (const auto& index : triangleIndices) {
                    if (data.vertices.size() >=
                        std::numeric_limits<uint32_t>::max())
                    {
                        throw std::runtime_error(
                            "Model has too many vertices!"
                        );
                    }

                    Vertex vertex{};

                    vertex.position = getPosition(index);
                    vertex.color =
                        data.materials[materialIndex].diffuseColor;

                    vertex.normal = faceNormal;

                    if (index.normal_index >= 0) {
                        const size_t offset =
                            static_cast<size_t>(
                                index.normal_index
                            ) * 3;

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
                            static_cast<size_t>(
                                index.texcoord_index
                            ) * 2;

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

                    data.indices.push_back(
                        static_cast<uint32_t>(
                            data.vertices.size()
                        )
                    );

                    data.vertices.push_back(vertex);
                    ++group.indexCount;
                }
            }

            indexOffset += faceVertexCount;
        }
    }

    if (data.vertices.empty()) {
        throw std::runtime_error(
            "Model contains no vertices!"
        );
    }

    return data;
}

Model::Model(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    const std::string& filename
)
    : Model(logicalDevice, physicalDevice, load(filename))
{
}

Model::Model(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice,
    MeshData data
)
    : vertexBuffer(logicalDevice, physicalDevice, data.vertices),
      indexBuffer(logicalDevice, physicalDevice, data.indices),
      materials(std::move(data.materials)),
      materialGroups(std::move(data.groups))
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

const std::vector<Model::Material>&
Model::getMaterials() const noexcept
{
    return materials;
}

const std::vector<Model::MaterialGroup>&
Model::getMaterialGroups() const noexcept
{
    return materialGroups;
}

}
