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
        const std::vector<uint32_t> &Indices,
        const std::string &MainPipelineShadersPath
    )   {
        Swapchain = std::make_unique<TecmaSwapchain>(
            Device,
            PhysicalDevice,
            Surface,
            SwapchainSupport,
            GraphicsSettings,
            PhysicalDeviceInformations.PhysicalDeviceMemoryProperties,
            Indices
        );

        MainPipeline = std::make_unique<TecmaPipeline>(
            Device,
            Swapchain->GetRenderPass(),
            GraphicsSettings,
            PhysicalDeviceInformations.PhysicalDeviceProperties,
            TecmaVkGraphicsPipeline,
            MainPipelineShadersPath
        );

        CurrentViewport.x = 0.0f;
        CurrentViewport.y = 0.0f;
        CurrentViewport.width = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.width);
        CurrentViewport.height = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.height);
        CurrentViewport.minDepth = 0.0f;
        CurrentViewport.maxDepth = 1.0f;

        CurrentScissor.offset = {0, 0};
        CurrentScissor.extent.width = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.width);
        CurrentScissor.extent.height = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.height);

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

        Swapchain->CleanTecmaSwapchainClass(
            Device
        );

        MainPipeline->CleanTecmaPipeline(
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

    void TecmaRenderSystem::RenderFrame(
        const VkDevice &Device,
        const VkQueue &BaseRenderQueue,
        const TecmaVkSwapchainSupport &SwapchainSupport
    )   {
        for(int i = 0; i < TMA_ENGINE_MAX_FRAMES_IN_FLIGHT; i++)    {
            Swapchain->AcquireNextSwaochainImage(
                Device,
                CurrentFrameIndex
            );

            BeginFrame(
                Device,
                SwapchainSupport
            );

            EndFrame(
                Device,
                BaseRenderQueue
            );

        }

    }

    void TecmaRenderSystem::BeginFrame(
        const VkDevice &Device,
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
        InheritanceInfo.framebuffer             = Swapchain->GetFramebuffers()[CurrentFrameIndex];
        InheritanceInfo.renderPass              = Swapchain->GetRenderPass();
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
        RenderPassBeginInfo.renderPass          = Swapchain->GetRenderPass();
        RenderPassBeginInfo.framebuffer         = Swapchain->GetFramebuffers()[CurrentFrameIndex];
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

            vkCmdBindPipeline(
                Commandbuffers[CurrentFrameIndex],
                VK_PIPELINE_BIND_POINT_GRAPHICS,
                MainPipeline->GetPipeline()
            );

            vkCmdSetViewport(Commandbuffers[CurrentFrameIndex], 0, 1, &CurrentViewport);
            vkCmdSetScissor(Commandbuffers[CurrentFrameIndex], 0, 1, &CurrentScissor);

            vkCmdDraw(Commandbuffers[CurrentFrameIndex], 3, 1, 0, 0);

        vkCmdEndRenderPass(
            Commandbuffers[CurrentFrameIndex]
        );

        Swapchain->PipelineBarrier(
            Device,
            Commandbuffers[CurrentFrameIndex]
        );
        
        vkEndCommandBuffer(
            Commandbuffers[CurrentFrameIndex]
        );

    }

    void TecmaRenderSystem::EndFrame(
        const VkDevice &Device,
        const VkQueue &Queue
    )    {
        Swapchain->SubmitCommandbuffer(
            Device,
            Queue,
            Commandbuffers[CurrentFrameIndex],
            CurrentFrameIndex
        );

        Swapchain->PresentQueue(
            Device,
            Queue,
            CurrentFrameIndex
        );

        CurrentFrameIndex = (CurrentFrameIndex + 1) % TMA_ENGINE_MAX_FRAMES_IN_FLIGHT;

    }

}