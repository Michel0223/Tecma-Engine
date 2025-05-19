#include "tecma_engine_render_system.hpp"

namespace TecmaEngine   {
    TecmaRenderSystem::TecmaRenderSystem(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface,
        const TecmaVkSwapchainSupport &SwapchainSupport,
        const VkCommandPool &MainGraphicsCommandPool,
        const TecmaRenderSystemTypeFlags RenderSystemTypeFlags,
        const TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
        const TecmaGraphicsSettings &GraphicsSettings,
        const std::vector<uint32_t> &Indices
    ) :
        Swapchain(
            Device,
            PhysicalDevice,
            Surface,
            SwapchainSupport,
            GraphicsSettings,
            PhysicalDeviceInformations.PhysicalDeviceMemoryProperties,
            Indices
        ),
        MainPipeline
            (
                Device,
                Swapchain.GetRenderPass(),
                GraphicsSettings,
                PhysicalDeviceInformations.PhysicalDeviceProperties,
                TecmaVkGraphicsPipeline,
                MainPipelineShadersPath
            )
    {
        AllocateCommandbuffers(
            Device,
            MainGraphicsCommandPool,
            SwapchainSupport
        );

        std::cout << "Created TecmaRenderSystem class with success." << std::endl;

    }

    void TecmaRenderSystem::CleanRenderSystemClass(
        const VkDevice &Device
    )   {

        Swapchain.CleanUpTecmaSwapchain(
            Device
        );

        MainPipeline.CleanTecmaPipeline(
            Device
        );

        std::cout << "Destroyed TecmaRenderSystem class with success." << std::endl;

    }

    void TecmaRenderSystem::AllocateCommandbuffers(
        const VkDevice &Device,
        const VkCommandPool &CommandPool,
        const TecmaVkSwapchainSupport &SwapchainSupport
    )  {
        VkCommandBufferAllocateInfo Info{};

        Commandbuffers.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);

        Info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        Info.pNext = nullptr;
        Info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        Info.commandBufferCount = static_cast<uint32_t>(Commandbuffers.size());
        Info.commandPool = CommandPool;

        if(
            vkAllocateCommandBuffers(
                Device,
                &Info,
                Commandbuffers.data()
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to allocate vector of VkCommandBuffer!");

    }

    void TecmaRenderSystem::BeginFrame(
        const TecmaVkSwapchainSupport           &SwapchainSupport
    )    {  
        VkCommandBufferInheritanceInfo          InheritanceInfo{};
        VkCommandBufferBeginInfo                CommandBufferBeginInfo{};
        VkClearValue                            ClearValues[2];
        VkRenderPassBeginInfo                   RenderPassBeginInfo{};

        InheritanceInfo.sType                   = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
        InheritanceInfo.pNext                   = nullptr;
        InheritanceInfo.subpass                 = 0;
        InheritanceInfo.pipelineStatistics      = 0;
        InheritanceInfo.framebuffer             = Swapchain.GetFramebuffers()[CurrentFrameIndex];
        InheritanceInfo.renderPass              = Swapchain.GetRenderPass();
        InheritanceInfo.occlusionQueryEnable    = VK_FALSE;
        InheritanceInfo.queryFlags              = 0;

        CommandBufferBeginInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        CommandBufferBeginInfo.pNext            = nullptr;
        CommandBufferBeginInfo.flags            = 0;
        CommandBufferBeginInfo.pInheritanceInfo = &InheritanceInfo;

        if(
            vkBeginCommandBuffer(
                Commandbuffers[CurrentFrameIndex],
                &CommandBufferBeginInfo
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to begin VkCommandBuffer");

        ClearValues[0].color                    = {0.0f, 1.0f, 0.0f, 1.0f};
        ClearValues[1].depthStencil             = {1.0f, 0};

        RenderPassBeginInfo.sType               = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        RenderPassBeginInfo.pNext               = nullptr;
        RenderPassBeginInfo.renderPass          = Swapchain.GetRenderPass();
        RenderPassBeginInfo.framebuffer         = Swapchain.GetFramebuffers()[CurrentFrameIndex];
        RenderPassBeginInfo.renderArea.offset.x = 0;
        RenderPassBeginInfo.renderArea.offset.y = 0;
        RenderPassBeginInfo.renderArea.extent   = SwapchainSupport.Capabilities.currentExtent;
        RenderPassBeginInfo.pClearValues        = ClearValues;
        RenderPassBeginInfo.clearValueCount     = sizeof(ClearValues) / sizeof(VkClearValue);

        vkCmdBeginRenderPass(
            Commandbuffers[CurrentFrameIndex],
            &RenderPassBeginInfo,
            VK_SUBPASS_CONTENTS_INLINE
        );

    }

    void TecmaRenderSystem::EndFrame()    {
        vkCmdEndRenderPass(
            Commandbuffers[CurrentFrameIndex]
        );
        
        vkEndCommandBuffer(
            Commandbuffers[CurrentFrameIndex]
        );

        CurrentFrameIndex = (CurrentFrameIndex + 1) % TMA_ENGINE_MAX_FRAMES_IN_FLIGHT;

    }

    void TecmaRenderSystem::SubmitCommandbuffers(
        const VkDevice &Device,
        const VkQueue &Queue
    )   {
        VkSubmitInfo Info{};
        VkPipelineStageFlags WaitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };

        Info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        Info.pNext = nullptr;
        Info.commandBufferCount = static_cast<uint32_t>(Commandbuffers.size());
        Info.pCommandBuffers = Commandbuffers.data();

        Info.pWaitDstStageMask = WaitStages;

    }

}