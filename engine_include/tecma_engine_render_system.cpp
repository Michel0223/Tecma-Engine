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
        const std::string &MainPipelineShadersPath,
        GLFWwindow* &Window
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

        UpdateViewportAndScissor(
            SwapchainSupport
        );

        Player = new TecmaCamera(
            Device,
            PhysicalDevice,
            PhysicalDeviceInformations.PhysicalDeviceMemoryProperties,
            Window,
            Indices,
            {2,0.5,2},
            {0,0,0},
            90.0f,
            1000.0f,
            0.01f,
            (CurrentViewport.width / CurrentViewport.height)
        );

        Model = new TecmaModel(
            Device,
            PhysicalDevice,
            PhysicalDeviceInformations.PhysicalDeviceMemoryProperties,
            Indices,
            "/home/michel0223/Pulpit/Tecma Engine/assets/models/obj/cottage_obj.obj"
        );

        Texture = new TecmaTexture();

        Texture->CreateTexture(
            Device,
            PhysicalDevice,
            GraphicsSettings,
            PhysicalDeviceInformations.PhysicalDeviceMemoryProperties,
            Indices
        );

        AllocateCommandbuffers(
            Device,
            MainGraphicsCommandPool,
            SwapchainSupport
        );

        std::cout << "Created TecmaRenderSystem class with success." << std::endl;

    }

    void TecmaRenderSystem::UpdateViewportAndScissor(
        const TecmaVkSwapchainSupport &SwapchainSupport
    )   {
        CurrentViewport.x = 0.0f;
        CurrentViewport.y = 0.0f;
        CurrentViewport.width = static_cast<float>(SwapchainSupport.Capabilities.currentExtent.width);
        CurrentViewport.height = static_cast<float>(SwapchainSupport.Capabilities.currentExtent.height);
        CurrentViewport.minDepth = 0.0f;
        CurrentViewport.maxDepth = 1.0f;

        CurrentScissor.offset = {0, 0};
        CurrentScissor.extent.width = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.width);
        CurrentScissor.extent.height = static_cast<uint32_t>(SwapchainSupport.Capabilities.currentExtent.height);

    }

    void TecmaRenderSystem::CleanRenderSystemClass(
        const VkDevice &Device
    )   {

        Player->CleanCameraClass(
            Device
        );

        Model->CleanModelClass(
            Device
        );

        Texture->CleanTecmaTexture(
            Device
        );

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
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceMemoryProperties &MemoryProperties,
        TecmaVkSwapchainSupport &SwapchainSupport,
        const std::vector<uint32_t> &Indices
    )   {
        if(FrameResult == VK_SUCCESS)   {
            Player->ControlCamera();

            FrameResult = Swapchain->AcquireNextSwaochainImage(
                Device,
                CurrentFrameIndex
            );
            if(
                FrameResult
                ==
                VK_ERROR_OUT_OF_DATE_KHR 
            )   {
                Swapchain->RecreateSwapchain(
                    Device,
                    PhysicalDevice,
                    Surface,
                    GraphicsSettings,
                    MemoryProperties,
                    SwapchainSupport,
                    Indices
                );
                std::cout << 
                    SwapchainSupport.Capabilities.currentExtent.width << 
                    " " << 
                    SwapchainSupport.Capabilities.currentExtent.height << 
                std::endl;
                UpdateViewportAndScissor(
                    SwapchainSupport
                );
                FrameResult = VK_SUCCESS;
                return;
            }
            else if(
                FrameResult == VK_SUCCESS 
            )   {
                BeginFrame(
                    Device,
                    SwapchainSupport
                );
            
                EndFrame(
                    Device,
                    BaseRenderQueue
                );
                if(
                    FrameResult
                    ==
                    VK_ERROR_OUT_OF_DATE_KHR ||
                    FrameResult
                    ==
                    VK_SUBOPTIMAL_KHR
                ) {
                    Swapchain->RecreateSwapchain(
                        Device,
                        PhysicalDevice,
                        Surface,
                        GraphicsSettings,
                        MemoryProperties,
                        SwapchainSupport,
                        Indices
                    );
                
                    UpdateViewportAndScissor(
                        SwapchainSupport
                    );
                
                    FrameResult = VK_SUCCESS;
                
                    return;
                
                }
            
                CurrentFrameIndex = (CurrentFrameIndex + 1) % TMA_ENGINE_MAX_FRAMES_IN_FLIGHT;
            }
        }

    }

    void TecmaRenderSystem::BeginFrame(
        const VkDevice &Device,
        const TecmaVkSwapchainSupport           &SwapchainSupport
    )    {  
        VkCommandBufferBeginInfo                CommandBufferBeginInfo{};
        VkClearValue                            ClearValues[2];
        VkRenderPassBeginInfo                   RenderPassBeginInfo{};

        CommandBufferBeginInfo.sType            = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        CommandBufferBeginInfo.pNext            = nullptr;
        CommandBufferBeginInfo.flags            = 0;
        CommandBufferBeginInfo.pInheritanceInfo = nullptr;

        if(
            vkResetCommandBuffer(
                Commandbuffers[CurrentFrameIndex], 
                0
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to reset VkCommandBuffer!");

        if(
            vkBeginCommandBuffer(
                Commandbuffers[CurrentFrameIndex],
                &CommandBufferBeginInfo
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to begin VkCommandBuffer");

        ClearValues[0].color                            = {0.01f, 0.01f, 0.01f, 1.0f};
        ClearValues[1].depthStencil                     = {1.0f, 0};

        RenderPassBeginInfo.sType                       = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        RenderPassBeginInfo.pNext                       = nullptr;
        RenderPassBeginInfo.renderPass                  = Swapchain->GetRenderPass();
        RenderPassBeginInfo.framebuffer                 = Swapchain->GetCurrentFramebuffer();
        RenderPassBeginInfo.renderArea.offset.x         = 0;
        RenderPassBeginInfo.renderArea.offset.y         = 0;
        RenderPassBeginInfo.renderArea.extent.width     = SwapchainSupport.Capabilities.currentExtent.width;
        RenderPassBeginInfo.renderArea.extent.height    = SwapchainSupport.Capabilities.currentExtent.height;
        RenderPassBeginInfo.pClearValues                = ClearValues;
        RenderPassBeginInfo.clearValueCount             = sizeof(ClearValues) / sizeof(VkClearValue);

        Texture->TextureBarrier(
            Commandbuffers[CurrentFrameIndex],
            Device,
            VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        );

        Texture->CopyBufferToImage(
            Commandbuffers[CurrentFrameIndex],
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        );

        Texture->TextureBarrier(
            Commandbuffers[CurrentFrameIndex],
            Device,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
        );

        vkCmdBeginRenderPass(
            Commandbuffers[CurrentFrameIndex],
            &RenderPassBeginInfo,
            VK_SUBPASS_CONTENTS_INLINE
        );

            MainPipeline->BindPipeline(
                Commandbuffers[CurrentFrameIndex]
            );

            vkCmdSetViewport(
                Commandbuffers[CurrentFrameIndex], 
                0, 
                1, 
                &CurrentViewport
            );
            
            vkCmdSetScissor(
                Commandbuffers[CurrentFrameIndex], 
                0, 
                1, 
                &CurrentScissor
            );


            MainPipeline->GetPipelineSupport().WriteImageToDescriptorSets(
                Commandbuffers[CurrentFrameIndex],
                Texture->GetVkImage(),
                Device,
                Texture->GetVkImageView(),
                VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL,
                Texture->GetVkSampler()
            );

            MainPipeline->BindDescriptorSets(
                Commandbuffers[CurrentFrameIndex]
            );

            Player->PushCameraUniformConstant(
                Commandbuffers[CurrentFrameIndex],
                MainPipeline->GetPipelineLayout()
            );
            Model->BindModelVertices(
                Commandbuffers[CurrentFrameIndex]
            );
            Model->BindModelIndices(
                Commandbuffers[CurrentFrameIndex]
            );

            vkCmdDrawIndexed(
                Commandbuffers[CurrentFrameIndex], 
                Model->GetIndices().size(), 
                1, 
                0, 
                0, 
                0
            );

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

        FrameResult = Swapchain->PresentQueue(
            Device,
            Queue,
            CurrentFrameIndex
        );

    }

}