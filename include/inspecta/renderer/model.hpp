/**
 * @file model.hpp
 * @brief Declares the 3D model management class.
 *
 * Provides functionality for loading 3D models, managing their geometry,
 * and storing material information and material groups.
 */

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

/**
 * @brief Manages a 3D model and its associated resources.
 *
 * The Model class is responsible for loading model data from a file,
 * creating the corresponding vertex and index buffers, and storing
 * material properties and material groups.
 *
 * It provides access to the model's geometry and material information
 * for use during rendering.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying resources.
 */
class Model {
public:
    /**
     * @brief Describes the material properties of a model.
     *
     * Stores the material name, diffuse and specular colors,
     * shininess, and associated diffuse texture path.
     */
    struct Material {
        /**
         * @brief Name of the material.
         */
        std::string name;

        /**
         * @brief Diffuse color of the material.
         */
        glm::vec3 diffuseColor{1.0f};

        /**
         * @brief Specular color of the material.
         */
        glm::vec3 specularColor{0.0f};

        /**
         * @brief Shininess factor of the material.
         *
         * Controls the sharpness of specular highlights.
         */
        float shininess{32.0f};

        /**
         * @brief Path to the material's diffuse texture.
         */
        std::string diffuseTexture;
    };

    /**
     * @brief Describes a group of indices associated with a material.
     *
     * Defines the material used by a portion of the model geometry
     * and identifies the corresponding range of indices.
     */
    struct MaterialGroup {
        /**
         * @brief Index of the material assigned to this group.
         */
        uint32_t materialIndex{0};

        /**
         * @brief Starting index of the group in the index buffer.
         */
        uint32_t firstIndex{0};

        /**
         * @brief Number of indices belonging to the group.
         */
        uint32_t indexCount{0};
    };

    /**
     * @brief Constructs a model from a file.
     *
     * Loads the model geometry and material information from the
     * specified file, then creates the corresponding vertex and
     * index buffers.
     *
     * @param logicalDevice Logical device used to create the GPU resources.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param filename Path to the model file.
     */
    Model(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::string& filename
    );

    /**
     * @brief Destroys the Model object.
     *
     * The underlying Vulkan resources are automatically released through RAII.
     */
    ~Model() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Model object.
     */
    Model(const Model&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Model object.
     *
     * @return Model& Reference to the current object.
     */
    Model& operator=(const Model&) = delete;

    /**
     * @brief Retrieves the model's vertex buffer.
     *
     * @return const VertexBuffer& Constant reference to the vertex buffer.
     */
    const VertexBuffer& getVertexBuffer() const noexcept;

    /**
     * @brief Retrieves the model's index buffer.
     *
     * @return const IndexBuffer& Constant reference to the index buffer.
     */
    const IndexBuffer& getIndexBuffer() const noexcept;

    /**
     * @brief Retrieves the model's materials.
     *
     * @return const std::vector<Material>& Constant reference to the material collection.
     */
    const std::vector<Material>& getMaterials() const noexcept;

    /**
     * @brief Retrieves the model's material groups.
     *
     * @return const std::vector<MaterialGroup>&
     * Constant reference to the material group collection.
     */
    const std::vector<MaterialGroup>& getMaterialGroups() const noexcept;

private:
    /**
     * @brief Stores the raw data loaded from a model file.
     *
     * Contains the model's vertices, indices, materials,
     * and material groups before GPU resource creation.
     */
    struct MeshData {
        /**
         * @brief Collection of model vertices.
         */
        std::vector<Vertex> vertices;

        /**
         * @brief Collection of vertex indices.
         */
        std::vector<uint32_t> indices;

        /**
         * @brief Collection of model materials.
         */
        std::vector<Material> materials;

        /**
         * @brief Collection of material groups.
         */
        std::vector<MaterialGroup> groups;
    };

    /**
     * @brief Loads model data from a file.
     *
     * Reads the specified model file and extracts its geometry,
     * materials, and material groups.
     *
     * @param filename Path to the model file.
     *
     * @return MeshData Loaded model data.
     */
    static MeshData load(const std::string& filename);

    /**
     * @brief Constructs a model from previously loaded mesh data.
     *
     * Creates the vertex and index buffers and initializes the
     * model's material information using the provided mesh data.
     *
     * @param logicalDevice Logical device used to create the GPU resources.
     * @param physicalDevice Physical device used to determine suitable memory properties.
     * @param data Previously loaded model data.
     */
    Model(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        MeshData data
    );

    /**
     * @brief Model vertex buffer.
     *
     * Stores the model's vertex data in GPU memory.
     */
    VertexBuffer vertexBuffer;

    /**
     * @brief Model index buffer.
     *
     * Stores the model's index data in GPU memory.
     */
    IndexBuffer indexBuffer;

    /**
     * @brief Collection of model materials.
     *
     * Stores the material properties used by the model.
     */
    std::vector<Material> materials;

    /**
     * @brief Collection of material groups.
     *
     * Defines the index ranges associated with each material.
     */
    std::vector<MaterialGroup> materialGroups;
};

}

#endif