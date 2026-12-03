/**
 * @file application.hpp
 * @brief Declares the main application class.
 *
 * Provides functionality for initializing, running, and managing
 * the application lifecycle, including window management, Vulkan
 * resource initialization, rendering, and swapchain recreation.
 */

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

/**
 * @brief Manages the main application lifecycle.
 *
 * The Application class is responsible for coordinating the different
 * components of the application, including window management, Vulkan
 * initialization, resource creation, and rendering.
 *
 * It manages the main application loop, handles frame rendering,
 * updates the camera, and recreates the swapchain when necessary.
 *
 * Vulkan resources are managed through smart pointers to ensure
 * proper ownership and automatic resource cleanup.
 *
 * Copy construction and copy assignment are disabled to prevent
 * copying of the application state and its associated resources.
 */
class Application {
    public:

    /**
     * @brief Constructs the application.
     *
     * Initializes the application state and creates the application window.
     */
    Application();

    /**
     * @brief Destroys the application.
     *
     * Releases the application resources and destroys the managed
     * Vulkan objects and window.
     */
    ~Application();

    /**
     * @brief Deleted copy constructor.
     *
     * Prevents copying of the Application object.
     */
    Application(const Application&) = delete;

    /**
     * @brief Deleted copy assignment operator.
     *
     * Prevents copy assignment of the Application object.
     *
     * @return Application& Reference to the current object.
     */
    Application& operator=(const Application&) = delete;

    /**
     * @brief Runs the application.
     *
     * Initializes the required resources and starts the main
     * application loop.
     */
    void run();

    private:

    /**
     * @brief Initializes the application resources.
     *
     * Creates and initializes the Vulkan instance, presentation surface,
     * physical and logical devices, swapchain, graphics pipeline,
     * rendering resources, model, textures, and descriptor resources.
     */
    void initialize();

    /**
     * @brief Executes the main application loop.
     *
     * Processes window events, updates the application state,
     * and renders frames until the application is requested to close.
     */
    void mainLoop();

    /**
     * @brief Renders a single frame.
     *
     * Handles frame synchronization, swapchain image acquisition,
     * command buffer submission, and image presentation.
     */
    void drawFrame();

    /**
     * @brief Recreates the swapchain and dependent resources.
     *
     * Rebuilds the swapchain and associated rendering resources
     * when the window dimensions change or the existing swapchain
     * becomes incompatible with the presentation surface.
     */
    void recreateSwapchain();

    /**
     * @brief Application window.
     *
     * Represents the main window used for rendering and input handling.
     * Initialized with a default resolution of 800x600 pixels.
     */
    Window window {800, 600, "Inspecta"};

    /**
     * @brief Vulkan instance.
     *
     * Manages the Vulkan instance and its associated initialization.
     */
    std::unique_ptr<Instance> instance;

    /**
     * @brief Vulkan presentation surface.
     *
     * Represents the surface associated with the application window.
     */
    std::unique_ptr<Surface> surface;

    /**
     * @brief Selected Vulkan physical device.
     *
     * Represents the GPU selected for rendering.
     */
    std::unique_ptr<PhysicalDevice> physicalDevice;

    /**
     * @brief Vulkan logical device.
     *
     * Manages the logical device used for rendering operations.
     */
    std::unique_ptr<LogicalDevice> logicalDevice;

    /**
     * @brief Vulkan swapchain.
     *
     * Manages the images used for presentation.
     */
    std::unique_ptr<Swapchain> swapchain;

    /**
     * @brief Depth buffer resources.
     *
     * Manages the depth image and associated resources used during rendering.
     */
    std::unique_ptr<DepthResources> depthResources;

    /**
     * @brief Graphics pipeline.
     *
     * Manages the graphics pipeline used to execute rendering commands.
     */
    std::unique_ptr<GraphicsPipeline> graphicsPipeline;

    /**
     * @brief Command and synchronization resources.
     *
     * Manages command buffers, semaphores, and fences required
     * for rendering frames.
     */
    std::unique_ptr<CommandResources> commandResources;

    /**
     * @brief Loaded 3D model.
     *
     * Stores the geometry and material information used for rendering.
     */
    std::unique_ptr<Model> model;

    /**
     * @brief Main texture.
     *
     * Stores the texture resource used by the application.
     */
    std::unique_ptr<Texture> texture;

    /**
     * @brief Collection of uniform buffers.
     *
     * Stores per-frame uniform data used by the graphics shaders.
     */
    std::vector<std::unique_ptr<UniformBuffer>> uniformBuffers;

    /**
     * @brief Descriptor resources.
     *
     * Manages descriptor sets used to bind uniform buffers and textures
     * to the graphics pipeline.
     */
    std::unique_ptr<DescriptorResources> descriptorResources;

    /**
     * @brief Application camera.
     *
     * Manages the camera position, orientation, and movement.
     */
    Camera camera;

    /**
     * @brief Timestamp of the previous frame.
     *
     * Used to calculate the elapsed time between frames for
     * frame-independent updates.
     */
    std::chrono::steady_clock::time_point lastFrameTime {
        std::chrono::steady_clock::now()
    };

    /**
     * @brief Collection of material textures.
     *
     * Owns the textures associated with the model's materials.
     */
    std::vector<std::unique_ptr<Texture>> materialTextures;

    /**
     * @brief Non-owning pointers to material textures.
     *
     * Provides access to the material textures without transferring
     * ownership, allowing them to be passed to descriptor resource
     * initialization.
     */
    std::vector<Texture*> materialTexturePointers;
};

}

#endif // INSPECTA_APPLICATION_HPP