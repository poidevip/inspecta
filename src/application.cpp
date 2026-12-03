#include <inspecta/application.hpp>

#include <inspecta/core/instance.hpp>
#include <inspecta/core/surface.hpp>
#include <inspecta/core/physical_device.hpp>
#include <inspecta/core/logical_device.hpp>
#include <inspecta/renderer/swapchain.hpp>
#include <inspecta/renderer/depth_resources.hpp>
#include <inspecta/renderer/graphics_pipeline.hpp>
#include <inspecta/renderer/command_resources.hpp>

#include <iostream>
#include <memory>

namespace inspecta {

Application::Application() = default;
Application::~Application() = default;

void Application::run()
{
    initialize();
    mainLoop();
}

void Application::initialize()
{
    instance = std::make_unique<Instance>();

    surface = std::make_unique<Surface>(
        *instance,
        window
    );

    physicalDevice = std::make_unique<PhysicalDevice>(
        *instance,
        *surface
    );

    logicalDevice = std::make_unique<LogicalDevice>(
        *physicalDevice
    );

    const auto properties =
        physicalDevice->getHandle().getProperties();

    std::cout
        << "Selected GPU: "
        << properties.deviceName
        << '\n';

    std::cout
        << "Maximum MSAA samples: "
        << vk::to_string(
            physicalDevice->getMaxUsableSampleCount()
        )
        << '\n';

    swapchain = std::make_unique<Swapchain>(
        *physicalDevice,
        *logicalDevice,
        *surface,
        window
    );

    std::cout
        << "Swapchain images: "
        << swapchain->getImages().size()
        << '\n';

    std::cout
        << "Swapchain extent: "
        << swapchain->getExtent().width
        << "x"
        << swapchain->getExtent().height
        << '\n';

    depthResources = std::make_unique<DepthResources>(
        *physicalDevice,
        *logicalDevice,
        *swapchain
    );

    std::cout
        << "Depth format: "
        << vk::to_string(depthResources->getFormat())
        << '\n';

    graphicsPipeline = std::make_unique<GraphicsPipeline>(
        *logicalDevice,
        *physicalDevice,
        *swapchain
    );

    std::cout << "Graphics pipeline created successfully!\n";

    commandResources = std::make_unique<CommandResources>(
        *logicalDevice,
        *physicalDevice
    );

    std::cout << "Command resources created successfully!\n";
}

void Application::mainLoop()
{
    while (!window.shouldClose()) {
        window.pollEvents();
    }

    if (logicalDevice) {
        logicalDevice->waitIdle();
    }
}

}
