#include <inspecta/renderer/command_resources.hpp>

#include <inspecta/core/logical_device.hpp>
#include <inspecta/core/physical_device.hpp>

#include <stdexcept>

namespace inspecta {

CommandResources::CommandResources(
    const LogicalDevice& logicalDevice,
    const PhysicalDevice& physicalDevice
)
{
    const auto& device = logicalDevice.getHandle();

    // Command pool

    const vk::CommandPoolCreateInfo poolInfo{
        .flags =
            vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
        .queueFamilyIndex = physicalDevice.getQueueFamilyIndex()
    };

    pool = vk::raii::CommandPool(device, poolInfo);

    // Command buffers

    const vk::CommandBufferAllocateInfo allocationInfo{
        .commandPool = *pool,
        .level = vk::CommandBufferLevel::ePrimary,
        .commandBufferCount = MAX_FRAMES_IN_FLIGHT
    };

    commandBuffers = device.allocateCommandBuffers(allocationInfo);

    // Synchronization objects

    const vk::SemaphoreCreateInfo semaphoreInfo{};

    const vk::FenceCreateInfo fenceInfo{
        .flags = vk::FenceCreateFlagBits::eSignaled
    };

    imageAvailableSemaphores.reserve(MAX_FRAMES_IN_FLIGHT);
    renderFinishedSemaphores.reserve(MAX_FRAMES_IN_FLIGHT);
    inFlightFences.reserve(MAX_FRAMES_IN_FLIGHT);

    for (uint32_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
        imageAvailableSemaphores.emplace_back(
            device,
            semaphoreInfo
        );

        renderFinishedSemaphores.emplace_back(
            device,
            semaphoreInfo
        );

        inFlightFences.emplace_back(
            device,
            fenceInfo
        );
    }
}

const vk::raii::CommandPool&
CommandResources::getPool() const noexcept
{
    return pool;
}

const std::vector<vk::raii::CommandBuffer>&
CommandResources::getCommandBuffers() const noexcept
{
    return commandBuffers;
}

const vk::raii::Semaphore&
CommandResources::getImageAvailableSemaphore(
    uint32_t frame
) const
{
    return imageAvailableSemaphores.at(frame);
}

const vk::raii::Semaphore&
CommandResources::getRenderFinishedSemaphore(
    uint32_t frame
) const
{
    return renderFinishedSemaphores.at(frame);
}

const vk::raii::Fence&
CommandResources::getInFlightFence(uint32_t frame) const
{
    return inFlightFences.at(frame);
}

uint32_t CommandResources::getCurrentFrame() const noexcept
{
    return currentFrame;
}

void CommandResources::advanceFrame() noexcept
{
    currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

}
