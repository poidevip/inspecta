#ifndef INSPECTA_APPLICATION_HPP
#define INSPECTA_APPLICATION_HPP

#include <inspecta/window.hpp>

#include <memory>

namespace inspecta {

class Instance;
class Surface;
class PhysicalDevice;
class LogicalDevice;
class Swapchain;
class DepthResources;
class GraphicsPipeline;
class CommandResources;

class Application {
    public:

    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void run();

    private:

    void initialize();
    void mainLoop();
    void drawFrame();

    Window window {800, 600, "Inspecta"};

    std::unique_ptr<Instance> instance;
    std::unique_ptr<Surface> surface;
    std::unique_ptr<PhysicalDevice> physicalDevice;
    std::unique_ptr<LogicalDevice> logicalDevice;
    std::unique_ptr<Swapchain> swapchain;
    std::unique_ptr<DepthResources> depthResources;
    std::unique_ptr<GraphicsPipeline> graphicsPipeline;
    std::unique_ptr<CommandResources> commandResources;
};

}

#endif // INSPECTA_APPLICATION_HPP
