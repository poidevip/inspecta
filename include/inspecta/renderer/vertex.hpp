/**
 * @file vertex.hpp
 * @brief Declares the vertex structure and Vulkan vertex input descriptions.
 *
 * Provides the vertex data layout and the corresponding Vulkan
 * binding and attribute descriptions required by the graphics pipeline.
 */

#ifndef INSPECTA_RENDERER_VERTEX_HPP
#define INSPECTA_RENDERER_VERTEX_HPP

#include <vulkan/vulkan_raii.hpp>
#include <glm/glm.hpp>

#include <array>
#include <cstddef>

namespace inspecta {

/**
 * @brief Represents a vertex used for rendering.
 *
 * The Vertex structure stores the geometric and visual attributes
 * associated with a vertex, including its position, color,
 * texture coordinates, and normal.
 *
 * It also provides static functions to describe the vertex input
 * binding and attribute layouts required by Vulkan.
 */
struct Vertex {
    /**
     * @brief Position of the vertex in model space.
     */
    glm::vec3 position;

    /**
     * @brief Color associated with the vertex.
     */
    glm::vec3 color;

    /**
     * @brief Texture coordinates associated with the vertex.
     */
    glm::vec2 texCoord;

    /**
     * @brief Normal vector of the vertex.
     *
     * Used for lighting calculations.
     */
    glm::vec3 normal;

    /**
     * @brief Retrieves the Vulkan vertex input binding description.
     *
     * Describes how vertex data is supplied to the graphics pipeline,
     * including the binding index, vertex stride, and input rate.
     *
     * @return vk::VertexInputBindingDescription Vertex input binding description.
     */
    static vk::VertexInputBindingDescription getBindingDescription()
    {
        return {
            .binding = 0,
            .stride = sizeof(Vertex),
            .inputRate = vk::VertexInputRate::eVertex
        };
    }

    /**
     * @brief Retrieves the Vulkan vertex input attribute descriptions.
     *
     * Describes the format, location, binding, and memory offset
     * of each vertex attribute.
     *
     * The attributes are position, color, texture coordinates,
     * and normal.
     *
     * @return std::array<vk::VertexInputAttributeDescription, 4>
     * Array containing the four vertex attribute descriptions.
     */
    static std::array<vk::VertexInputAttributeDescription, 4>
    getAttributeDescriptions()
    {
        return {
            vk::VertexInputAttributeDescription{
                .location = 0,
                .binding = 0,
                .format = vk::Format::eR32G32B32Sfloat,
                .offset = offsetof(Vertex, position)
            },
            vk::VertexInputAttributeDescription{
                .location = 1,
                .binding = 0,
                .format = vk::Format::eR32G32B32Sfloat,
                .offset = offsetof(Vertex, color)
            },
            vk::VertexInputAttributeDescription{
                .location = 2,
                .binding = 0,
                .format = vk::Format::eR32G32Sfloat,
                .offset = offsetof(Vertex, texCoord)
            },
            vk::VertexInputAttributeDescription{
                .location = 3,
                .binding = 0,
                .format = vk::Format::eR32G32B32Sfloat,
                .offset = offsetof(Vertex, normal)
            }
        };
    }
};

}

#endif