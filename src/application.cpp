#include <inspecta/application.hpp>

#include <inspecta/core/instance.hpp>
#include <inspecta/core/surface.hpp>
#include <inspecta/core/physical_device.hpp>
#include <inspecta/core/logical_device.hpp>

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
