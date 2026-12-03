
#ifndef INSPECTA_RENDERER_TEXTURE_HPP
#define INSPECTA_RENDERER_TEXTURE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <string>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class Texture {
public:
    Texture(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        const std::string& filename
    );

    ~Texture() = default;

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    const vk::raii::ImageView& getImageView() const noexcept;
    const vk::raii::Sampler& getSampler() const noexcept;

private:
    vk::raii::Image image {nullptr};
    vk::raii::DeviceMemory memory {nullptr};
    vk::raii::ImageView imageView {nullptr};
    vk::raii::Sampler sampler {nullptr};
};

}

#endif
