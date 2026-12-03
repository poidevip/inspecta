#ifndef INSPECTA_RENDERER_SWAPCHAIN_HPP
#define INSPECTA_RENDERER_SWAPCHAIN_HPP

#include <vulkan/vulkan_raii.hpp>

#include <vector>

namespace inspecta {

class PhysicalDevice;
class LogicalDevice;
class Surface;
class Window;

class Swapchain {
public:
    Swapchain(
        const PhysicalDevice& physicalDevice,
        const LogicalDevice& logicalDevice,
        const Surface& surface,
        const Window& window
    );

    ~Swapchain() = default;

    Swapchain(const Swapchain&) = delete;
    Swapchain& operator=(const Swapchain&) = delete;

    const vk::raii::SwapchainKHR& getHandle() const noexcept;
    const std::vector<vk::Image>& getImages() const noexcept;
    const std::vector<vk::raii::ImageView>& getImageViews() const noexcept;

    vk::Format getImageFormat() const noexcept;
    vk::Extent2D getExtent() const noexcept;

private:
    vk::SurfaceFormatKHR chooseSurfaceFormat(
        const std::vector<vk::SurfaceFormatKHR>& formats
    ) const;

    vk::PresentModeKHR choosePresentMode(
        const std::vector<vk::PresentModeKHR>& modes
    ) const;

    vk::Extent2D chooseExtent(
        const vk::SurfaceCapabilitiesKHR& capabilities,
        const Window& window
    ) const;

    vk::raii::SwapchainKHR handle {nullptr};

    std::vector<vk::Image> images;
    std::vector<vk::raii::ImageView> imageViews;

    vk::Format imageFormat {};
    vk::Extent2D extent {};
};

}

#endif
