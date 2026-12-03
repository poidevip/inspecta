/**
 * @file instance.hpp
 * @brief Declares the Vulkan instance management class.
 *
 * Provides functionality for creating and managing a Vulkan instance,
 * including the setup of the debug messenger and the retrieval of
 * required instance extensions.
 */

#ifndef INSPECTA_CORE_INSTANCE_HPP
#define INSPECTA_CORE_INSTANCE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <vector>

namespace inspecta {

/**
 * @brief Manages the lifetime and configuration of a Vulkan instance.
 *
 * The Instance class is responsible for initializing the Vulkan context,
 * creating the Vulkan instance, and setting up the debug messenger.
 *
 * Copy construction and copy assignment are disabled to ensure unique
 * ownership of the underlying Vulkan resources.
 */
class Instance {
    public:

    /**
     * @brief Constructs and initializes a Vulkan instance.
     *
     * Creates the Vulkan instance and sets up the debug messenger.
     */
    Instance();

    /**
     * @brief Destroys the Instance object.
     *
     * Vulkan resources are automatically released through RAII.
     */
    ~Instance() = default;

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Instance object.
     */
    Instance(const Instance&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Instance object.
     *
     * @return Instance& Reference to the current object.
     */
    Instance& operator=(const Instance&) = delete;

    /**
     * @brief Retrieves the underlying Vulkan instance handle.
     *
     * @return const vk::raii::Instance& Constant reference to the Vulkan instance.
     */
    const vk::raii::Instance& getHandle() const noexcept;

    private:

    /**
     * @brief Creates the Vulkan instance.
     *
     * Initializes the Vulkan instance using the required extensions
     * and configuration.
     */
    void createInstance();

    /**
     * @brief Sets up the Vulkan debug messenger.
     *
     * Registers the debug callback to receive Vulkan validation
     * and diagnostic messages.
     */
    void setupDebugMessenger();

    /**
     * @brief Retrieves the required Vulkan instance extensions.
     *
     * Collects the extensions needed to create the Vulkan instance.
     *
     * @return std::vector<const char*> List of required extension names.
     */
    std::vector<const char*> getRequiredExtensions() const;

    /**
     * @brief Vulkan debug messenger callback.
     *
     * Handles validation layer and diagnostic messages generated
     * by the Vulkan implementation.
     *
     * @param severity Severity level of the debug message.
     * @param type Type of the debug message.
     * @param callbackData Pointer to the debug message information.
     * @param userData User-defined data passed to the callback.
     *
     * @return vk::Bool32 Indicates whether the Vulkan call should be aborted.
     */
    static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(
        vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
        vk::DebugUtilsMessageTypeFlagsEXT type,
        const vk::DebugUtilsMessengerCallbackDataEXT* callbackData,
        void* userData
    );

    /**
     * @brief Vulkan RAII context.
     *
     * Provides access to Vulkan functions and manages the Vulkan
     * loader context.
     */
    vk::raii::Context context;

    /**
     * @brief Vulkan RAII instance handle.
     *
     * Represents the created Vulkan instance.
     */
    vk::raii::Instance handle {nullptr};

    /**
     * @brief Vulkan debug messenger handle.
     *
     * Receives debug and validation messages from the Vulkan instance.
     */
    vk::raii::DebugUtilsMessengerEXT debugMessenger {nullptr};
};

}

#endif // INSPECTA_CORE_INSTANCE_HPP