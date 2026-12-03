#ifndef INSPECTA_RENDERER_UNIFORM_BUFFER_HPP
#define INSPECTA_RENDERER_UNIFORM_BUFFER_HPP

#include <inspecta/renderer/buffer.hpp>

#include <glm/glm.hpp>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;


struct UniformBufferObject {
    alignas(16) glm::mat4 model;
    alignas(16) glm::mat4 view;
    alignas(16) glm::mat4 proj;

    alignas(16) glm::vec4 lightDirection;
    alignas(16) glm::vec4 lightColor;
    alignas(16) glm::vec4 ambientColor;

    alignas(16) glm::vec4 cameraPosition;

    alignas(16) glm::vec4 materialProperties;
};



class UniformBuffer {
public:
    UniformBuffer(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice
    );

    void update(const UniformBufferObject& ubo);

    const vk::raii::Buffer& getHandle() const noexcept;

private:
    Buffer buffer;
};

}

#endif
