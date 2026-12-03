#ifndef INSPECTA_APPLICATION_HPP
#define INSPECTA_APPLICATION_HPP

#include <inspecta/window.hpp>
#include <inspecta/renderer/camera.hpp>

#include <memory>
#include <vector>
#include <chrono>

namespace inspecta {

class Instance;
class Surface;
class PhysicalDevice;
class LogicalDevice;
class Swapchain;
class DepthResources;
class GraphicsPipeline;
class CommandResources;
class Texture;
class Model;
class UniformBuffer;
class DescriptorResources;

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
    void recreateSwapchain();

    Window window {800, 600, "Inspecta"};

    std::unique_ptr<Instance> instance;
    std::unique_ptr<Surface> surface;
    std::unique_ptr<PhysicalDevice> physicalDevice;
    std::unique_ptr<LogicalDevice> logicalDevice;
    std::unique_ptr<Swapchain> swapchain;
    std::unique_ptr<DepthResources> depthResources;
    std::unique_ptr<GraphicsPipeline> graphicsPipeline;
    std::unique_ptr<CommandResources> commandResources;
    std::unique_ptr<Model> model;
    std::unique_ptr<Texture> texture;
    std::vector<std::unique_ptr<UniformBuffer>> uniformBuffers;
    std::unique_ptr<DescriptorResources> descriptorResources;

    Camera camera;
    std::chrono::steady_clock::time_point lastFrameTime {
        std::chrono::steady_clock::now()
    };

    std::vector<std::unique_ptr<Texture>> materialTextures;
    std::vector<Texture*> materialTexturePointers;
};

}

#endif // INSPECTA_APPLICATION_HPP
