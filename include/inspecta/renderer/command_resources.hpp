/**
 * @file command_resources.hpp
 * @brief Declares the Vulkan command and synchronization resources class.
 *
 * Provides functionality for managing command pools, command buffers,
 * semaphores, and fences required for rendering and frame synchronization.
 */

#ifndef INSPECTA_RENDERER_COMMAND_RESOURCES_HPP
#define INSPECTA_RENDERER_COMMAND_RESOURCES_HPP

#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <vector>

namespace inspecta {

class LogicalDevice;
class PhysicalDevice;

/**
 * @brief Manages Vulkan command buffers and synchronization resources.
 *
 * The CommandResources class is responsible for creating and managing
 * the command pool, command buffers, and synchronization primitives
 * required for rendering multiple frames in flight.
 *
 * It maintains separate synchronization resources for frame management
 * and swapchain image presentation.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class CommandResources {
public:
    /**
     * @brief Maximum number of frames processed simultaneously.
     */
    static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 2;

    /**
     * @brief Constructs the command and synchronization resources.
     *
     * Creates the command pool, allocates command buffers, and initializes
     * the semaphores and fences required for frame synchronization.
     *
     * @param logicalDevice Logical device used to create the resources.
     * @param physicalDevice Physical device used to retrieve queue family information.
     * @param swapchainImageCount Number of images in the swapchain.
     */
    CommandResources(
        const LogicalDevice& logicalDevice,
        const PhysicalDevice& physicalDevice,
        uint32_t swapchainImageCount
    );

    /**
     * @brief Destroys the CommandResources object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~CommandResources() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the CommandResources object.
     */
    CommandResources(const CommandResources&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the CommandResources object.
     *
     * @return CommandResources& Reference to the current object.
     */
    CommandResources& operator=(const CommandResources&) = delete;

    /**
     * @brief Retrieves the Vulkan command pool.
     *
     * @return const vk::raii::CommandPool& Constant reference to the command pool.
     */
    const vk::raii::CommandPool& getPool() const noexcept;

    /**
     * @brief Retrieves the allocated command buffers.
     *
     * @return const std::vector<vk::raii::CommandBuffer>&
     * Constant reference to the command buffer collection.
     */
    const std::vector<vk::raii::CommandBuffer>&
    getCommandBuffers() const noexcept;

    /**
     * @brief Retrieves the image-available semaphore for a frame.
     *
     * The semaphore is used to synchronize image acquisition with
     * command buffer submission.
     *
     * @param frame Index of the frame in flight.
     *
     * @return const vk::raii::Semaphore& Constant reference to the semaphore.
     */
    const vk::raii::Semaphore& getImageAvailableSemaphore(
        uint32_t frame
    ) const;

    /**
     * @brief Retrieves the render-finished semaphore for a swapchain image.
     *
     * The semaphore is used to synchronize rendering completion
     * with image presentation.
     *
     * @param imageIndex Index of the swapchain image.
     *
     * @return const vk::raii::Semaphore& Constant reference to the semaphore.
     */
    const vk::raii::Semaphore& getRenderFinishedSemaphore(
        uint32_t imageIndex
    ) const;

    /**
     * @brief Retrieves the in-flight fence for a frame.
     *
     * The fence is used to synchronize CPU execution with the completion
     * of GPU operations associated with a frame.
     *
     * @param frame Index of the frame in flight.
     *
     * @return const vk::raii::Fence& Constant reference to the fence.
     */
    const vk::raii::Fence& getInFlightFence(
        uint32_t frame
    ) const;

    /**
     * @brief Retrieves the current frame index.
     *
     * @return uint32_t Index of the current frame in flight.
     */
    uint32_t getCurrentFrame() const noexcept;

    /**
     * @brief Advances to the next frame in flight.
     *
     * Updates the current frame index, wrapping around when the maximum
     * number of frames in flight is reached.
     */
    void advanceFrame() noexcept;

private:
    /**
     * @brief Vulkan command pool.
     *
     * Used to allocate and manage command buffers.
     */
    vk::raii::CommandPool pool {nullptr};

    /**
     * @brief Collection of allocated command buffers.
     *
     * Contains the command buffers used to record rendering commands
     * for the swapchain images.
     */
    std::vector<vk::raii::CommandBuffer> commandBuffers;

    /**
     * @brief Semaphores signaling image availability.
     *
     * Contains one semaphore per frame in flight, used to synchronize
     * swapchain image acquisition with command submission.
     */
    std::vector<vk::raii::Semaphore> imageAvailableSemaphores;

    /**
     * @brief Semaphores signaling rendering completion.
     *
     * Contains semaphores associated with swapchain images, used to
     * synchronize rendering completion with image presentation.
     */
    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;

    /**
     * @brief Fences tracking frame execution completion.
     *
     * Contains one fence per frame in flight, allowing the CPU to wait
     * until the GPU has completed the corresponding frame.
     */
    std::vector<vk::raii::Fence> inFlightFences;

    /**
     * @brief Index of the current frame in flight.
     *
     * Used to select the synchronization resources associated
     * with the frame currently being processed.
     */
    uint32_t currentFrame {0};
};

}

#endif // INSPECTA_RENDERER_COMMAND_RESOURCES_HPP