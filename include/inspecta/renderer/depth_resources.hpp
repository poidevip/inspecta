#ifndef INSPECTA_RENDERER_DEPTH_RESOURCES_HPP
#define INSPECTA_RENDERER_DEPTH_RESOURCES_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class PhysicalDevice;
class LogicalDevice;
class Swapchain;

class DepthResources {
public:
    DepthResources(
        const PhysicalDevice& physicalDevice,
        const LogicalDevice& logicalDevice,
        const Swapchain& swapchain
    );

    ~DepthResources() = default;

    DepthResources(const DepthResources&) = delete;
    DepthResources& operator=(const DepthResources&) = delete;

    const vk::raii::Image& getImage() const noexcept;
    const vk::raii::DeviceMemory& getMemory() const noexcept;
    const vk::raii::ImageView& getImageView() const noexcept;
    vk::Format getFormat() const noexcept;

private:
    vk::raii::Image image {nullptr};
    vk::raii::DeviceMemory memory {nullptr};
    vk::raii::ImageView imageView {nullptr};
    vk::Format format {vk::Format::eUndefined};
};

}

#endif
