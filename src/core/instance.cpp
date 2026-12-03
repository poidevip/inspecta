#include <inspecta/core/instance.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <ranges>

namespace inspecta {

namespace {

#ifdef NDEBUG
constexpr bool enableValidationLayers = false;
#else
constexpr bool enableValidationLayers = true;
#endif

const std::vector<const char*> validationLayers {
    "VK_LAYER_KHRONOS_validation"
};

}

Instance::Instance()
{
    createInstance();
    setupDebugMessenger();
}

const vk::raii::Instance& Instance::getHandle() const noexcept
{
    return handle;
}

void Instance::createInstance()
{
    constexpr vk::ApplicationInfo applicationInfo {
        .pApplicationName = "Inspecta",
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "Inspecta",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion = vk::ApiVersion14
    };

    std::vector<const char*> requiredLayers;

    if constexpr (enableValidationLayers) {
        requiredLayers = validationLayers;
    }

    const auto availableLayers =
        context.enumerateInstanceLayerProperties();

    for (const char* requiredLayer : requiredLayers) {
        const bool supported = std::ranges::any_of(
            availableLayers,
            [requiredLayer](const auto& layer) {
                return std::strcmp(
                    layer.layerName,
                    requiredLayer
                ) == 0;
            }
        );

        if (!supported) {
            throw std::runtime_error(
                std::string("Required validation layer unavailable: ")
                + requiredLayer
            );
        }
    }

    const auto requiredExtensions = getRequiredExtensions();
    const auto availableExtensions =
        context.enumerateInstanceExtensionProperties();

    for (const char* requiredExtension : requiredExtensions) {
        const bool supported = std::ranges::any_of(
            availableExtensions,
            [requiredExtension](const auto& extension) {
                return std::strcmp(
                    extension.extensionName,
                    requiredExtension
                ) == 0;
            }
        );

        if (!supported) {
            throw std::runtime_error(
                std::string("Required instance extension unavailable: ")
                + requiredExtension
            );
        }
    }

    const vk::InstanceCreateInfo createInfo {
        .pApplicationInfo = &applicationInfo,
        .enabledLayerCount = static_cast<uint32_t>(
            requiredLayers.size()
        ),
        .ppEnabledLayerNames = requiredLayers.data(),
        .enabledExtensionCount = static_cast<uint32_t>(
            requiredExtensions.size()
        ),
        .ppEnabledExtensionNames = requiredExtensions.data()
    };

    handle = vk::raii::Instance(context, createInfo);
}

void Instance::setupDebugMessenger()
{
    if constexpr (!enableValidationLayers) {
        return;
    }

    constexpr vk::DebugUtilsMessageSeverityFlagsEXT severityFlags {
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eError
    };

    constexpr vk::DebugUtilsMessageTypeFlagsEXT messageTypeFlags {
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
        vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance |
        vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation
    };

    const vk::DebugUtilsMessengerCreateInfoEXT createInfo {
        .messageSeverity = severityFlags,
        .messageType = messageTypeFlags,
        .pfnUserCallback = debugCallback
    };

    debugMessenger = handle.createDebugUtilsMessengerEXT(createInfo);
}

std::vector<const char*> Instance::getRequiredExtensions() const
{
    uint32_t extensionCount = 0;

    const char** glfwExtensions =
        glfwGetRequiredInstanceExtensions(&extensionCount);

    if (!glfwExtensions || extensionCount == 0) {
        throw std::runtime_error(
            "Failed to retrieve GLFW Vulkan extensions!"
        );
    }

    std::vector<const char*> extensions(
        glfwExtensions,
        glfwExtensions + extensionCount
    );

    if constexpr (enableValidationLayers) {
        extensions.push_back(
            vk::EXTDebugUtilsExtensionName
        );
    }

    return extensions;
}

VKAPI_ATTR vk::Bool32 VKAPI_CALL Instance::debugCallback(
    vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
    vk::DebugUtilsMessageTypeFlagsEXT type,
    const vk::DebugUtilsMessengerCallbackDataEXT* callbackData,
    void*
)
{
    if (severity >= vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning) {
        std::cerr
            << "Vulkan validation: "
            << vk::to_string(type)
            << ": "
            << callbackData->pMessage
            << '\n';
    }

    return vk::False;
}

}
