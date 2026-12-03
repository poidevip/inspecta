/**
 * @file logical_device.hpp
 * @brief Declares the Vulkan logical device management class.
 *
 * Provides functionality for creating and managing a Vulkan logical
 * device and retrieving its associated graphics queue.
 */

#ifndef INSPECTA_CORE_LOGICAL_DEVICE_HPP
#define INSPECTA_CORE_LOGICAL_DEVICE_HPP

#include <vulkan/vulkan_raii.hpp>

namespace inspecta {

class PhysicalDevice;

/**
 * @brief Manages the lifetime and operations of a Vulkan logical device.
 *
 * The LogicalDevice class is responsible for creating a logical device
 * from a selected physical device and retrieving its associated queue.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class LogicalDevice {
    public:

    /**
     * @brief Constructs a logical device from a physical device.
     *
     * Creates a Vulkan logical device using the specified physical device
     * and retrieves its associated queue.
     *
     * @param physicalDevice Physical device used to create the logical device.
     */
    explicit LogicalDevice(const PhysicalDevice& physicalDevice);

    /**
     * @brief Destroys the LogicalDevice object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~LogicalDevice() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the LogicalDevice object.
     */
    LogicalDevice(const LogicalDevice&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the LogicalDevice object.
     *
     * @return LogicalDevice& Reference to the current object.
     */
    LogicalDevice& operator=(const LogicalDevice&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan logical device handle.
     *
     * @return const vk::raii::Device& Constant reference to the logical device.
     */
    const vk::raii::Device& getHandle() const noexcept;

    /**
     * @brief Retrieves the logical device queue.
     *
     * @return const vk::raii::Queue& Constant reference to the device queue.
     */
    const vk::raii::Queue& getQueue() const noexcept;

    /**
     * @brief Waits for the logical device to become idle.
     *
     * Blocks execution until all previously submitted commands
     * on the device have completed.
     */
    void waitIdle() const;

    private:

    /**
     * @brief Vulkan RAII logical device handle.
     *
     * Represents the created Vulkan logical device.
     */
    vk::raii::Device handle {nullptr};

    /**
     * @brief Vulkan RAII queue handle.
     *
     * Represents the queue retrieved from the logical device.
     */
    vk::raii::Queue queue {nullptr};
};

}

#endif // INSPECTA_CORE_LOGICAL_DEVICE_HPP