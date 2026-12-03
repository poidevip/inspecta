#ifndef INSPECTA_CORE_INSTANCE_HPP
#define INSPECTA_CORE_INSTANCE_HPP

#include <vulkan/vulkan_raii.hpp>

#include <vector>

namespace inspecta {

class Instance {
    public:

    Instance();
    ~Instance() = default;

    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;

    const vk::raii::Instance& getHandle() const noexcept;

    private:

    void createInstance();
    void setupDebugMessenger();

    std::vector<const char*> getRequiredExtensions() const;

    static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(
        vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
        vk::DebugUtilsMessageTypeFlagsEXT type,
        const vk::DebugUtilsMessengerCallbackDataEXT* callbackData,
        void* userData
    );

    vk::raii::Context context;

    vk::raii::Instance handle {nullptr};

    vk::raii::DebugUtilsMessengerEXT debugMessenger {nullptr};
};

}

#endif // INSPECTA_CORE_INSTANCE_HPP
