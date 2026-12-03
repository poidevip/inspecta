#include <inspecta/application.hpp>

#include <inspecta/core/instance.hpp>
#include <inspecta/core/surface.hpp>
#include <inspecta/core/physical_device.hpp>
#include <inspecta/core/logical_device.hpp>
#include <inspecta/renderer/swapchain.hpp>
#include <inspecta/renderer/depth_resources.hpp>
#include <inspecta/renderer/graphics_pipeline.hpp>
#include <inspecta/renderer/command_resources.hpp>
#include <inspecta/renderer/model.hpp>
#include <inspecta/renderer/texture.hpp>
#include <inspecta/renderer/uniform_buffer.hpp>
#include <inspecta/renderer/descriptor_resources.hpp>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

#include <GLFW/glfw3.h>

#include <chrono>
#include <iostream>
#include <memory>
#include <limits>
#include <array>
#include <stdexcept>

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
        *physicalDevice,
        static_cast<uint32_t>(swapchain->getImages().size())
    );

    std::cout << "Command resources created successfully!\n";

    // Model

    model = std::make_unique<Model>(
        *logicalDevice,
        *physicalDevice,
        "models/viking_room.obj"
    );

    std::cout << "Model loaded successfully!\n";

    // Fallback texture

    texture = std::make_unique<Texture>(
        *logicalDevice,
        *physicalDevice,
        "textures/viking_room.png"
    );

    // Material textures

    const auto& materials = model->getMaterials();

    materialTextures.reserve(materials.size());
    materialTexturePointers.reserve(materials.size());

    for (const auto& material : materials) {
        if (material.diffuseTexture.empty()) {
            materialTexturePointers.push_back(texture.get());
            continue;
        }

        auto materialTexture = std::make_unique<Texture>(
            *logicalDevice,
            *physicalDevice,
            material.diffuseTexture
        );

        materialTexturePointers.push_back(
            materialTexture.get()
        );

        materialTextures.push_back(
            std::move(materialTexture)
        );
    }

    std::cout << "Material textures loaded successfully!\n";

    // Uniform buffers

    uniformBuffers.reserve(
        CommandResources::MAX_FRAMES_IN_FLIGHT
    );

    for (uint32_t i = 0;
        i < CommandResources::MAX_FRAMES_IN_FLIGHT;
        ++i)
    {
        uniformBuffers.emplace_back(
            std::make_unique<UniformBuffer>(
                *logicalDevice,
                *physicalDevice
            )
        );
    }

    std::cout << "Uniform buffers created successfully!\n";

    // Descriptor resources

    std::vector<UniformBuffer*> uniformBufferPointers;

    for (const auto& uniformBuffer : uniformBuffers) {
        uniformBufferPointers.push_back(uniformBuffer.get());
    }

    descriptorResources = std::make_unique<DescriptorResources>(
        *logicalDevice,
        *graphicsPipeline,
        uniformBufferPointers,
        materialTexturePointers
    );

    std::cout << "Descriptor resources created successfully!\n";
}

void Application::recreateSwapchain()
{
    int width = 0;
    int height = 0;

    glfwGetFramebufferSize(
        window.getHandle(),
        &width,
        &height
    );

    // A minimized window can have a zero-sized framebuffer.
    while (width == 0 || height == 0) {
        window.waitEvents();

        glfwGetFramebufferSize(
            window.getHandle(),
            &width,
            &height
        );
    }

    logicalDevice->waitIdle();

    // Destroy resources depending on the old swapchain.
    commandResources.reset();
    graphicsPipeline.reset();
    depthResources.reset();
    swapchain.reset();

    // Create the new swapchain.
    swapchain = std::make_unique<Swapchain>(
        *physicalDevice,
        *logicalDevice,
        *surface,
        window
    );

    depthResources = std::make_unique<DepthResources>(
        *physicalDevice,
        *logicalDevice,
        *swapchain
    );

    graphicsPipeline = std::make_unique<GraphicsPipeline>(
        *logicalDevice,
        *physicalDevice,
        *swapchain
    );

    commandResources = std::make_unique<CommandResources>(
        *logicalDevice,
        *physicalDevice,
        static_cast<uint32_t>(
            swapchain->getImages().size()
        )
    );

    window.resetResized();

    std::cout
        << "Swapchain recreated: "
        << swapchain->getExtent().width
        << "x"
        << swapchain->getExtent().height
        << '\n';
}

void Application::mainLoop()
{
    while (!window.shouldClose()) {
        window.pollEvents();
        drawFrame();
    }

    if (logicalDevice) {
        logicalDevice->waitIdle();
    }
}

void Application::drawFrame()
{
    const auto& device = logicalDevice->getHandle();
    const auto& queue = logicalDevice->getQueue();

    const uint32_t frame = commandResources->getCurrentFrame();

    const auto& fence =
        commandResources->getInFlightFence(frame);

    const auto& imageAvailable =
        commandResources->getImageAvailableSemaphore(frame);

    const auto& commandBuffer =
        commandResources->getCommandBuffers()[frame];

    // Wait for the previous frame

    device.waitForFences(*fence, VK_TRUE, UINT64_MAX);

    static const auto startTime = std::chrono::steady_clock::now();

    const auto currentTime = std::chrono::steady_clock::now();

    const float elapsedTime =
        std::chrono::duration<float>(
            currentTime - startTime
        ).count();

    UniformBufferObject ubo{};

    ubo.model = glm::rotate(
        glm::mat4(1.0f),
        elapsedTime * glm::radians(30.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    const auto frameTime = std::chrono::steady_clock::now();

    const float deltaTime =
        std::chrono::duration<float>(
            frameTime - lastFrameTime
        ).count();

    lastFrameTime = frameTime;

    camera.update(
        window.getHandle(),
        window.consumeScrollOffset(),
        deltaTime
    );

    ubo.view = camera.getViewMatrix();

    ubo.cameraPosition = glm::vec4(
        camera.getPosition(),
        1.0f
    );

    ubo.materialProperties = glm::vec4(
        0.2f,  // Specular strength
        24.0f,  // Shininess
        0.0f,
        0.0f
    );

    ubo.proj = glm::perspectiveRH_ZO(
        glm::radians(45.0f),
        static_cast<float>(swapchain->getExtent().width) /
            static_cast<float>(swapchain->getExtent().height),
        0.1f,
        100.0f
    );

    ubo.proj[1][1] *= -1.0f;

    ubo.lightDirection = glm::vec4(
        glm::normalize(glm::vec3(-0.5f, -1.0f, -0.8f)),
        0.0f
    );

    ubo.lightColor = glm::vec4(
        0.85f,
        0.82f,
        0.75f,
        1.0f
    );

    ubo.ambientColor = glm::vec4(
        0.18f,
        0.18f,
        0.22f,
        1.0f
    );

    uniformBuffers[frame]->update(ubo);

    // Acquire swapchain image

    const auto [result, imageIndex] =
        swapchain->getHandle().acquireNextImage(
            UINT64_MAX,
            *imageAvailable
        );

    if (result == vk::Result::eErrorOutOfDateKHR) {
        recreateSwapchain();
        return;
    }

    const bool acquireSuboptimal =
        result == vk::Result::eSuboptimalKHR;

    const auto& renderFinished =
        commandResources->getRenderFinishedSemaphore(imageIndex);

    // Reset command buffer and fence

    commandBuffer.reset({});

    const vk::CommandBufferBeginInfo beginInfo{};

    commandBuffer.begin(beginInfo);

    // Transition swapchain image to color attachment

    const auto image = swapchain->getImages()[imageIndex];

    const vk::ImageMemoryBarrier2 colorBarrier{
        .srcStageMask = vk::PipelineStageFlagBits2::eNone,
        .srcAccessMask = {},
        .dstStageMask =
            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        .dstAccessMask =
            vk::AccessFlagBits2::eColorAttachmentWrite,
        .oldLayout = vk::ImageLayout::eUndefined,
        .newLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = image,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    const vk::ImageMemoryBarrier2 depthBarrier{
        .srcStageMask = vk::PipelineStageFlagBits2::eNone,
        .srcAccessMask = {},
        .dstStageMask =
            vk::PipelineStageFlagBits2::eEarlyFragmentTests |
            vk::PipelineStageFlagBits2::eLateFragmentTests,
        .dstAccessMask =
            vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
        .oldLayout = vk::ImageLayout::eUndefined,
        .newLayout = vk::ImageLayout::eDepthAttachmentOptimal,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = *depthResources->getImage(),
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eDepth,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    const vk::DependencyInfo depthDependency{
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &depthBarrier
    };

    commandBuffer.pipelineBarrier2(depthDependency);

    const vk::DependencyInfo colorDependency{
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &colorBarrier
    };

    commandBuffer.pipelineBarrier2(colorDependency);

    // Dynamic rendering attachments

    vk::ClearValue colorClear{};
    colorClear.color = vk::ClearColorValue{
        std::array<float, 4>{0.025f, 0.035f, 0.055f, 1.0f}
    };

    vk::ClearValue depthClear{};
    depthClear.depthStencil = vk::ClearDepthStencilValue{
        1.0f,
        0
    };

    const vk::RenderingAttachmentInfo colorAttachment{
        .imageView =
            *swapchain->getImageViews()[imageIndex],
        .imageLayout =
            vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eStore,
        .clearValue = colorClear
    };

    const vk::RenderingAttachmentInfo depthAttachment{
        .imageView = *depthResources->getImageView(),
        .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eDontCare,
        .clearValue = depthClear
    };

    const vk::RenderingInfo renderingInfo{
        .renderArea = {
            .offset = {0, 0},
            .extent = swapchain->getExtent()
        },
        .layerCount = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments = &colorAttachment,
        .pDepthAttachment = &depthAttachment
    };

    commandBuffer.beginRendering(renderingInfo);

    // Dynamic viewport and scissor

    const vk::Viewport viewport{
        .x = 0.0f,
        .y = 0.0f,
        .width = static_cast<float>(
            swapchain->getExtent().width
        ),
        .height = static_cast<float>(
            swapchain->getExtent().height
        ),
        .minDepth = 0.0f,
        .maxDepth = 1.0f
    };

    const vk::Rect2D scissor{
        .offset = {0, 0},
        .extent = swapchain->getExtent()
    };

    commandBuffer.setViewport(0, viewport);
    commandBuffer.setScissor(0, scissor);

    // Bind graphics pipeline

    commandBuffer.bindPipeline(
        vk::PipelineBindPoint::eGraphics,
        *graphicsPipeline->getHandle()
    );

    // Bind vertex buffer

    commandBuffer.bindVertexBuffers(
        0,
        *model->getVertexBuffer().getHandle(),
        vk::DeviceSize{0}
    );

    // Bind index buffer

    commandBuffer.bindIndexBuffer(
        *model->getIndexBuffer().getHandle(),
        0,
        vk::IndexType::eUint32
    );

    // Draw each material group

    for (const auto& group : model->getMaterialGroups()) {
        const auto& descriptorSet =
            descriptorResources->getSet(
                frame,
                group.materialIndex
            );

        commandBuffer.bindDescriptorSets(
            vk::PipelineBindPoint::eGraphics,
            *graphicsPipeline->getLayout(),
            0,
            *descriptorSet,
            {}
        );

        commandBuffer.drawIndexed(
            group.indexCount,
            1,
            group.firstIndex,
            0,
            0
        );
    }

    commandBuffer.endRendering();

    // Transition image to presentation layout

    const vk::ImageMemoryBarrier2 presentBarrier{
        .srcStageMask =
            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        .srcAccessMask =
            vk::AccessFlagBits2::eColorAttachmentWrite,
        .dstStageMask = vk::PipelineStageFlagBits2::eNone,
        .dstAccessMask = {},
        .oldLayout =
            vk::ImageLayout::eColorAttachmentOptimal,
        .newLayout =
            vk::ImageLayout::ePresentSrcKHR,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image = image,
        .subresourceRange = {
            .aspectMask = vk::ImageAspectFlagBits::eColor,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    const vk::DependencyInfo presentDependency{
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers = &presentBarrier
    };

    commandBuffer.pipelineBarrier2(presentDependency);

    commandBuffer.end();

    // Reset fence immediately before submission

    device.resetFences(*fence);

    // Submit command buffer

    const vk::CommandBufferSubmitInfo commandBufferInfo{
        .commandBuffer = *commandBuffer
    };

    const vk::SemaphoreSubmitInfo waitInfo{
        .semaphore = *imageAvailable,
        .stageMask =
            vk::PipelineStageFlagBits2::eColorAttachmentOutput
    };

    const vk::SemaphoreSubmitInfo signalInfo{
        .semaphore = *renderFinished,
        .stageMask = vk::PipelineStageFlagBits2::eAllGraphics
    };

    const vk::SubmitInfo2 submitInfo{
        .waitSemaphoreInfoCount = 1,
        .pWaitSemaphoreInfos = &waitInfo,
        .commandBufferInfoCount = 1,
        .pCommandBufferInfos = &commandBufferInfo,
        .signalSemaphoreInfoCount = 1,
        .pSignalSemaphoreInfos = &signalInfo
    };

    queue.submit2(submitInfo, *fence);

    // Present
    const vk::Semaphore renderFinishedHandle = *renderFinished;
    const vk::SwapchainKHR swapchainHandle =
        *swapchain->getHandle();

    const vk::PresentInfoKHR presentInfo{
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &renderFinishedHandle,
        .swapchainCount = 1,
        .pSwapchains = &swapchainHandle,
        .pImageIndices = &imageIndex
    };

    const vk::Result presentResult =
        queue.presentKHR(presentInfo);

    commandResources->advanceFrame();

    if (
        presentResult == vk::Result::eErrorOutOfDateKHR ||
        presentResult == vk::Result::eSuboptimalKHR ||
        acquireSuboptimal ||
        window.wasResized()
    ) {
        recreateSwapchain();
    }
}

}
