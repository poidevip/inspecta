#ifndef INSPECTA_RENDERER_COMMAND_RESOURCES_HPP
#define INSPECTA_RENDERER_COMMAND_RESOURCES_HPP

#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <vector>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

class CommandResources {
public:
    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    CommandResources(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        uint32_t swapchainImageCount
    );

    ~CommandResources() = default;

    CommandResources(const CommandResources&) = delete;
    CommandResources& operator=(const CommandResources&) = delete;

    const vk::raii::CommandPool& getPool() const noexcept;

    const std::vector<vk::raii::CommandBuffer>&
    getCommandBuffers() const noexcept;

    const vk::raii::Semaphore& getImageAvailableSemaphore(
        uint32_t frame
    ) const;

    const vk::raii::Semaphore& getRenderFinishedSemaphore(
        uint32_t imageIndex
    ) const;

    const vk::raii::Fence& getInFlightFence(
        uint32_t frame
    ) const;

    uint32_t getCurrentFrame() const noexcept;
    void advanceFrame() noexcept;

private:
    vk::raii::CommandPool pool {nullptr};

    std::vector<vk::raii::CommandBuffer> commandBuffers;

    std::vector<vk::raii::Semaphore> imageAvailableSemaphores;
    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
    std::vector<vk::raii::Fence> inFlightFences;

    uint32_t currentFrame {0};
};

}

#endif // INSPECTA_RENDERER_COMMAND_RESOURCES_HPP
