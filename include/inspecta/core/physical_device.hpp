/**
 * @file physical_device.hpp
 * @brief Declares the Vulkan physical device selection and query class.
 *
 * Provides functionality for selecting a suitable Vulkan physical device,
 * querying its capabilities, and retrieving information required for
 * logical device creation and resource allocation.
 */

#ifndef INSPECTA_CORE_PHYSICAL_DEVICE_HPP
#define INSPECTA_CORE_PHYSICAL_DEVICE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <vector>

namespace inspecta {

class Instance;
class Surface;

/**
 * @brief Manages the selection and properties of a Vulkan physical device.
 *
 * The PhysicalDevice class is responsible for selecting a suitable physical
 * device based on its queue families, supported extensions, required
 * features, and surface compatibility.
 *
 * It also provides utility functions for querying device capabilities,
 * including sample counts, memory types, and supported image formats.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resource.
 */
class PhysicalDevice {
    public:

    /**
     * @brief Constructs and selects a suitable physical device.
     *
     * Enumerates the available physical devices and selects one that
     * satisfies the application's requirements.
     *
     * @param instance Vulkan instance used to enumerate physical devices.
     * @param surface Surface used to check presentation compatibility.
     */
    PhysicalDevice(
        const Instance& instance,
        const Surface& surface
    );

    /**
     * @brief Destroys the PhysicalDevice object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~PhysicalDevice() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the PhysicalDevice object.
     */
    PhysicalDevice(const PhysicalDevice&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the PhysicalDevice object.
     *
     * @return PhysicalDevice& Reference to the current object.
     */
    PhysicalDevice& operator=(const PhysicalDevice&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan physical device handle.
     *
     * @return const vk::raii::PhysicalDevice& Constant reference to the physical device.
     */
    const vk::raii::PhysicalDevice& getHandle() const noexcept;

    /**
     * @brief Retrieves the selected queue family index.
     *
     * @return uint32_t Index of the queue family supporting the required operations.
     */
    uint32_t getQueueFamilyIndex() const noexcept;

    /**
     * @brief Retrieves the maximum usable sample count.
     *
     * Determines the highest sample count supported by both color and
     * depth framebuffer attachments.
     *
     * @return vk::SampleCountFlagBits Maximum supported sample count.
     */
    vk::SampleCountFlagBits getMaxUsableSampleCount() const;

    /**
     * @brief Finds a suitable memory type.
     *
     * Searches the physical device's memory properties for a memory type
     * satisfying the specified type filter and property requirements.
     *
     * @param typeFilter Bitmask specifying the acceptable memory types.
     * @param properties Required memory property flags.
     *
     * @return uint32_t Index of the first matching memory type.
     */
    uint32_t findMemoryType(
        uint32_t typeFilter,
        vk::MemoryPropertyFlags properties
    ) const;

    /**
     * @brief Finds a supported image format.
     *
     * Searches the provided candidate formats for one supporting the
     * specified tiling mode and format features.
     *
     * @param candidates List of candidate image formats.
     * @param tiling Requested image tiling mode.
     * @param features Required format feature flags.
     *
     * @return vk::Format First format satisfying the requirements.
     */
    vk::Format findSupportedFormat(
        const std::vector<vk::Format>& candidates,
        vk::ImageTiling tiling,
        vk::FormatFeatureFlags features
    ) const;

    /**
     * @brief Finds a suitable depth buffer format.
     *
     * Searches for a depth format supported by the physical device.
     *
     * @return vk::Format Supported depth buffer format.
     */
    vk::Format findDepthFormat() const;

    private:

    /**
     * @brief Checks whether a physical device is suitable.
     *
     * Evaluates the device's queue families, surface compatibility,
     * required extensions, and required features.
     *
     * @param device Physical device to evaluate.
     * @param surface Surface used to check presentation compatibility.
     *
     * @return bool True if the device satisfies all requirements, false otherwise.
     */
    bool isSuitable(
        const vk::raii::PhysicalDevice& device,
        const Surface& surface
    ) const;

    /**
     * @brief Finds a suitable queue family.
     *
     * Searches the physical device's queue families for one supporting
     * the required queue operations and surface presentation.
     *
     * @param device Physical device whose queue families are examined.
     * @param surface Surface used to check presentation support.
     *
     * @return uint32_t Index of the suitable queue family.
     */
    uint32_t findQueueFamily(
        const vk::raii::PhysicalDevice& device,
        const Surface& surface
    ) const;

    /**
     * @brief Checks support for the required device extensions.
     *
     * Determines whether the physical device supports all extensions
     * required by the application.
     *
     * @param device Physical device to evaluate.
     *
     * @return bool True if all required extensions are supported, false otherwise.
     */
    bool supportsRequiredExtensions(
        const vk::raii::PhysicalDevice& device
    ) const;

    /**
     * @brief Checks support for the required device features.
     *
     * Determines whether the physical device supports all Vulkan features
     * required by the application.
     *
     * @param device Physical device to evaluate.
     *
     * @return bool True if all required features are supported, false otherwise.
     */
    bool supportsRequiredFeatures(
        const vk::raii::PhysicalDevice& device
    ) const;

    /**
     * @brief Vulkan RAII physical device handle.
     *
     * Represents the selected physical device.
     */
    vk::raii::PhysicalDevice handle {nullptr};

    /**
     * @brief Index of the selected queue family.
     *
     * Identifies the queue family supporting the required operations
     * and surface presentation.
     */
    uint32_t queueFamilyIndex {~0u};
};

}

#endif // INSPECTA_CORE_PHYSICAL_DEVICE_HPP