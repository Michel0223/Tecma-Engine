#include "tecma_engine_swapchain.hpp"

namespace TecmaEngine   {
    TecmaSwapchain::TecmaSwapchain(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface,
        const TecmaVkSwapchainSupport &SwapchainSupport,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
        const std::vector<uint32_t> &Indices    
    )   {
        CreateSwapchain(
            Device,
            PhysicalDevice,
            Surface,
            SwapchainSupport,
            Indices
        );

        CreateSwapchainImagesViews(
            Device
        );

        CreateRenderPass(
            Device,
            SwapchainSupport
        );

        CreateSynchronizationObjects(
            Device
        );

        CreateDepthResources(
            Device,
            PhysicalDevice,
            SwapchainSupport,
            GraphicsSettings,
            PhysicalDeviceMemoryProperties,
            Indices
        );

        CreateFramebuffers(
            Device,
            SwapchainSupport
        );

        std::cout << "Created TecmaSwapchain class with success." << std::endl;

    }

    const VkSwapchainKHR &TecmaSwapchain::GetSwapchain() const { return Swapchain; }
    const VkRenderPass &TecmaSwapchain::GetRenderPass() const { return RenderPass; }
    const std::vector<VkFramebuffer> &TecmaSwapchain::GetFramebuffers() const { return Framebuffers; }
    const VkFramebuffer &TecmaSwapchain::GetCurrentFramebuffer() const { return Framebuffers[CurrentImageIndex]; }

    void TecmaSwapchain::CleanTecmaSwapchainClass(
        const VkDevice &Device
    )    {
        vkDeviceWaitIdle(Device);

        for(auto& Framebuffer : Framebuffers)
            vkDestroyFramebuffer(
                Device,
                Framebuffer,
                nullptr
            );

        for(int i = 0; i < DepthImages.size(); i++) {
            vkDestroyImage(
                Device,
                DepthImages[i],
                nullptr
            );

            vkDestroyImageView(
                Device,
                DepthImagesViews[i],
                nullptr
            );

            vkFreeMemory(
                Device,
                DepthImagesMemory[i],
                nullptr
            );

        }

        vkDestroyRenderPass(
            Device,
            RenderPass,
            nullptr
        );

        for(int i = 0; i < TMA_ENGINE_MAX_FRAMES_IN_FLIGHT; i++)    {
            vkDestroyFence(
                Device,
                FencesInFlight[i],
                nullptr
            );

            vkDestroySemaphore(
                Device,
                ImageAvailableSemaphores[i],
                nullptr
            );

            vkDestroySemaphore(
                Device,
                RenderFinishedSemaphores[i],
                nullptr
            );

        }
        
        for(auto& ImageView : SwapchainImagesViews) 
            vkDestroyImageView(
                Device,
                ImageView,
                nullptr
            );

        vkDestroySwapchainKHR(
            Device, 
            Swapchain, 
            nullptr
        );

        std::cout << "Destroyed TecmaSwapchain class with success." << std::endl;

    }

    const VkResult TecmaSwapchain::AcquireNextSwaochainImage(
        const VkDevice &Device,
        const uint32_t &CurrentFrameIndex
    )   {
        if(
            vkWaitForFences(
                Device, 
                1, 
                &FencesInFlight[CurrentFrameIndex], 
                VK_TRUE, 
                UINT64_MAX
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to wait for VkFence!");

        if(
            vkResetFences(
                Device, 
                1, 
                &FencesInFlight[CurrentFrameIndex]
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to reset VkFence!");

        const VkResult Result = vkAcquireNextImageKHR(
            Device,
            Swapchain,
            UINT64_MAX,
            ImageAvailableSemaphores[CurrentFrameIndex],
            VK_NULL_HANDLE,
            &CurrentImageIndex
        );

        return Result;

    }

    void TecmaSwapchain::SubmitCommandbuffer(
        const VkDevice &Device,
        const VkQueue &Queue,
        const VkCommandBuffer &Commandbuffer,
        const uint32_t &CurrentFrameIndex
    )   {
        VkSubmitInfo Info{};
        VkPipelineStageFlags WaitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
        VkSemaphore WaitSemaphores[] = { ImageAvailableSemaphores[CurrentFrameIndex] };
        VkSemaphore SignalSemaphores[] = { RenderFinishedSemaphores[CurrentFrameIndex] };

        Info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        Info.pNext = nullptr;
        Info.commandBufferCount = 1;
        Info.pCommandBuffers = &Commandbuffer;
        Info.pWaitDstStageMask = WaitStages;
        Info.waitSemaphoreCount = 1;
        Info.pWaitSemaphores = WaitSemaphores;
        Info.signalSemaphoreCount = 1;
        Info.pSignalSemaphores = SignalSemaphores;

        if(
            vkQueueSubmit(
                Queue,
                1,
                &Info,
                FencesInFlight[CurrentFrameIndex]
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to submit VkQueue!");

        if(
            vkQueueWaitIdle(
                Queue
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("failed to wait for VkQueue!");

    }

    const VkResult TecmaSwapchain::PresentQueue(
        const VkDevice &Device,
        const VkQueue &Queue,
        const uint32_t &CurrentFrameIndex
    )   {
        VkPresentInfoKHR Info{};
        VkSwapchainKHR Swapchains[] = { Swapchain };
        VkSemaphore SignalSemaphores[] = { RenderFinishedSemaphores[CurrentFrameIndex] };

        Info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        Info.pNext = nullptr;
        Info.pResults = nullptr;
        Info.pSwapchains = Swapchains;
        Info.swapchainCount = 1;
        Info.pImageIndices = &CurrentImageIndex;
        Info.waitSemaphoreCount = 1;
        Info.pWaitSemaphores = SignalSemaphores;

        const VkResult Result = vkQueuePresentKHR(
            Queue,
            &Info
        );

        return Result;

    }

    void TecmaSwapchain::PipelineBarrier(
        const VkDevice &Device,
        const VkCommandBuffer &Commandbuffer
    )   {
        VkImageMemoryBarrier Barrier{};
        Barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        Barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        Barrier.dstAccessMask = 0;
        Barrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        Barrier.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        Barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        Barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        Barrier.image = SwapchainImages[CurrentImageIndex];
        Barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        Barrier.subresourceRange.baseMipLevel = 0;
        Barrier.subresourceRange.levelCount = 1;
        Barrier.subresourceRange.baseArrayLayer = 0;
        Barrier.subresourceRange.layerCount = 1;

        vkCmdPipelineBarrier(
            Commandbuffer,
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,  
            VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,           
            0,
            0, 
            nullptr,
            0, 
            nullptr,
            1, 
            &Barrier
        );

    }

    void TecmaSwapchain::RecreateSwapchain(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceMemoryProperties &MemoryProperties,
        TecmaVkSwapchainSupport &SwapchainSupport,
        const std::vector<uint32_t> &Indices
    )   {
        vkDeviceWaitIdle(Device);

        for(auto& Framebuffer : Framebuffers)
            vkDestroyFramebuffer(
                Device,
                Framebuffer,
                nullptr
            );

        for(int i = 0; i < DepthImages.size(); i++) {
            vkDestroyImage(
                Device,
                DepthImages[i],
                nullptr
            );

            vkDestroyImageView(
                Device,
                DepthImagesViews[i],
                nullptr
            );

            vkFreeMemory(
                Device,
                DepthImagesMemory[i],
                nullptr
            );

        }

        for(int i = 0; i < TMA_ENGINE_MAX_FRAMES_IN_FLIGHT; i++)    {
            vkDestroyFence(
                Device,
                FencesInFlight[i],
                nullptr
            );

            vkDestroySemaphore(
                Device,
                ImageAvailableSemaphores[i],
                nullptr
            );

            vkDestroySemaphore(
                Device,
                RenderFinishedSemaphores[i],
                nullptr
            );

        }

        vkDestroyRenderPass(
            Device,
            RenderPass,
            nullptr
        );
        
        for(auto& ImageView : SwapchainImagesViews) 
            vkDestroyImageView(
                Device,
                ImageView,
                nullptr
            );

        VkSwapchainKHR NewSwapchain = VK_NULL_HANDLE;

        SwapchainSupport.UpdateCapabilities(
            PhysicalDevice,
            Surface
        );

        VkSwapchainCreateInfoKHR Info{};

        Info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        Info.clipped = VK_TRUE;
        Info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        Info.imageArrayLayers = 1;
        Info.oldSwapchain = Swapchain;
        Info.surface = Surface;
        Info.imageColorSpace = TMA_ENGINE_USING_VK_COLOR_SPACE;
        Info.imageFormat = TMA_ENGINE_USING_VK_FORMAT;
        Info.queueFamilyIndexCount = static_cast<uint32_t>(Indices.size());
        Info.pQueueFamilyIndices = Indices.data();
        Info.presentMode = SwapchainSupport.PresentMode;

        Info.imageExtent.width = SwapchainSupport.Capabilities.currentExtent.width;
        Info.imageExtent.height = SwapchainSupport.Capabilities.currentExtent.height;
        Info.preTransform = SwapchainSupport.Capabilities.currentTransform;
        Info.minImageCount = static_cast<uint32_t>(SwapchainSupport.Capabilities.minImageCount + 1);

        if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR; }

        if(
            vkCreateSwapchainKHR(
                Device,
                &Info,
                nullptr,
                &NewSwapchain
            )
            !=
            VK_SUCCESS ||
            NewSwapchain 
            == 
            VK_NULL_HANDLE
        ) throw std::runtime_error("Failed to recreate VkSwapchainKHR!");

        vkDestroySwapchainKHR(
            Device,
            Swapchain,
            nullptr
        );

        Swapchain = NewSwapchain;

        CreateSwapchainImagesViews(
            Device
        );

        CreateRenderPass(
            Device,
            SwapchainSupport
        );

        CreateDepthResources(
            Device,
            PhysicalDevice,
            SwapchainSupport,
            GraphicsSettings,
            MemoryProperties,
            Indices
        );

        CreateSynchronizationObjects(
            Device
        );

        CreateFramebuffers(
            Device,
            SwapchainSupport
        );

    }

    void TecmaSwapchain::CreateSwapchain(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface,
        const TecmaVkSwapchainSupport &SwapchainSupport,
        const std::vector<uint32_t> &Indices
    )   {
        VkSwapchainCreateInfoKHR Info{};

        Info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        Info.clipped = VK_TRUE;
        Info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        Info.imageArrayLayers = 1;
        Info.oldSwapchain = VK_NULL_HANDLE;
        Info.surface = Surface;
        Info.imageColorSpace = TMA_ENGINE_USING_VK_COLOR_SPACE;
        Info.imageFormat = TMA_ENGINE_USING_VK_FORMAT;
        Info.queueFamilyIndexCount = static_cast<uint32_t>(Indices.size());
        Info.pQueueFamilyIndices = Indices.data();
        Info.presentMode = SwapchainSupport.PresentMode;

        Info.imageExtent.width = SwapchainSupport.Capabilities.currentExtent.width;
        Info.imageExtent.height = SwapchainSupport.Capabilities.currentExtent.height;
        Info.preTransform = SwapchainSupport.Capabilities.currentTransform;
        Info.minImageCount = static_cast<uint32_t>(SwapchainSupport.Capabilities.minImageCount + 1);

        if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR; }
        else if(SwapchainSupport.Capabilities.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) { Info.compositeAlpha = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR; }

        if(
            vkCreateSwapchainKHR(
                Device,
                &Info,
                nullptr,
                &Swapchain
            ) 
            != 
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkSwapchainKHR");

    }

    void TecmaSwapchain::CreateSwapchainImagesViews(
        const VkDevice &Device
    )   {
        uint32_t Count = 0;

        if(
            vkGetSwapchainImagesKHR(
                Device, 
                Swapchain, 
                &Count, 
                nullptr
            ) 
            != 
            VK_SUCCESS ||
            Count == 0
        )   throw std::runtime_error("Failed to get VkImage from VkSwapchainKHR!");

        SwapchainImages.resize(Count);

        if(
            vkGetSwapchainImagesKHR(
                Device, 
                Swapchain, 
                &Count, 
                SwapchainImages.data()
            ) 
            != 
            VK_SUCCESS
        )   throw std::runtime_error("Failed to get VkImage from VkSwapchainKHR!");

        VkImageViewCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.format = TMA_ENGINE_USING_VK_FORMAT;
        Info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        Info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        Info.subresourceRange.baseArrayLayer = 0;
        Info.subresourceRange.baseMipLevel = 0;
        Info.subresourceRange.layerCount = 1;
        Info.subresourceRange.levelCount = 1;
        Info.components.r = VK_COMPONENT_SWIZZLE_R;
        Info.components.g = VK_COMPONENT_SWIZZLE_G;
        Info.components.b = VK_COMPONENT_SWIZZLE_B;
        Info.components.a = VK_COMPONENT_SWIZZLE_A;

        SwapchainImagesViews.resize(SwapchainImages.size());

        int Index = 0;

        for(auto& ImageView : SwapchainImagesViews) {
            Info.image = SwapchainImages[Index];

            if(
                vkCreateImageView(
                    Device, 
                    &Info, 
                    nullptr, 
                    &SwapchainImagesViews[Index]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkImageView for VkSwapchainKHR!");

            Index++;

        }

    }

    void TecmaSwapchain::CreateRenderPass(
        const VkDevice &Device,
        const TecmaVkSwapchainSupport &SwapchainSupport
    )   {
        VkRenderPassCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.attachmentCount = static_cast<uint32_t>(SwapchainSupport.RenderPassAttachmentsDescriptions.size());
        Info.dependencyCount = static_cast<uint32_t>(SwapchainSupport.RenderPassSubpassDependencies.size());
        Info.subpassCount = static_cast<uint32_t>(SwapchainSupport.RenderPassSubpassDescriptions.size());
        Info.pAttachments = SwapchainSupport.RenderPassAttachmentsDescriptions.data();
        Info.pDependencies = SwapchainSupport.RenderPassSubpassDependencies.data();
        Info.pSubpasses = SwapchainSupport.RenderPassSubpassDescriptions.data();

        if(
            vkCreateRenderPass(
                Device,
                &Info,
                nullptr,
                &RenderPass
            ) 
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkRenderPass!");

    }

    void TecmaSwapchain::CreateSynchronizationObjects(
        const VkDevice &Device
    )   {
        ImageAvailableSemaphores.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);
        RenderFinishedSemaphores.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);
        FencesInFlight.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);
        ImagesInFlight.resize(SwapchainImages.size(), VK_NULL_HANDLE);

        VkFenceCreateInfo FenceInfo{};
        VkSemaphoreCreateInfo SemaphoreInfo{};

        FenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        FenceInfo.pNext = nullptr;
        FenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        SemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        SemaphoreInfo.pNext = nullptr;
        SemaphoreInfo.flags = 0;

        for(int i = 0; i < TMA_ENGINE_MAX_FRAMES_IN_FLIGHT; i++)    {
            if(
                vkCreateFence(
                    Device, 
                    &FenceInfo, 
                    nullptr, 
                    &FencesInFlight[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkFence!");

            if(
                vkCreateSemaphore(
                    Device, 
                    &SemaphoreInfo, 
                    nullptr, 
                    &ImageAvailableSemaphores[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkSemaphore!");

            if(
                vkCreateSemaphore(
                    Device, 
                    &SemaphoreInfo, 
                    nullptr, 
                    &RenderFinishedSemaphores[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkSemaphore!");

        }

    }

    void TecmaSwapchain::CreateDepthResources(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const TecmaVkSwapchainSupport &SwapchainSupport,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
        const std::vector<uint32_t> &Indices
    )   {
        DepthImages.resize(SwapchainImages.size());
        DepthImagesMemory.resize(SwapchainImages.size());
        DepthImagesViews.resize(SwapchainImages.size());

        VkImageCreateInfo ImageInfo{};
        VkImageViewCreateInfo ImageViewInfo{};

        ImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        ImageInfo.pNext = nullptr;
        ImageInfo.flags = 0;
        ImageInfo.format = TMA_ENGINE_USING_VK_DEPTH_FORMAT;
        ImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        ImageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        ImageInfo.imageType = VK_IMAGE_TYPE_2D;
        ImageInfo.extent.width = SwapchainSupport.Capabilities.currentExtent.width;
        ImageInfo.extent.height = SwapchainSupport.Capabilities.currentExtent.height;
        ImageInfo.extent.depth = 1.0f;
        ImageInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
        ImageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        ImageInfo.arrayLayers = 1;
        ImageInfo.mipLevels =  static_cast<uint32_t>(std::floor(std::log2(std::max(SwapchainSupport.Capabilities.currentExtent.width, SwapchainSupport.Capabilities.currentExtent.height)))) + 1;
        ImageInfo.samples = GraphicsSettings.TecmaSample;
        ImageInfo.queueFamilyIndexCount = static_cast<uint32_t>(Indices.size());
        ImageInfo.pQueueFamilyIndices = Indices.data();

        ImageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        ImageViewInfo.pNext = nullptr;
        ImageViewInfo.flags = 0;
        ImageViewInfo.format = TMA_ENGINE_USING_VK_DEPTH_FORMAT;
        ImageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        ImageViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        ImageViewInfo.subresourceRange.baseArrayLayer = 0;
        ImageViewInfo.subresourceRange.baseMipLevel = 0;
        ImageViewInfo.subresourceRange.layerCount = 1;
        ImageViewInfo.subresourceRange.levelCount = 1;
        ImageViewInfo.components.r = VK_COMPONENT_SWIZZLE_R;
        ImageViewInfo.components.g = VK_COMPONENT_SWIZZLE_G;
        ImageViewInfo.components.b = VK_COMPONENT_SWIZZLE_B;
        ImageViewInfo.components.a = VK_COMPONENT_SWIZZLE_A;


        for(int i = 0; i < DepthImages.size(); i++) {
            VkMemoryAllocateInfo AllocationInfo{};
            vkCreateImage(Device, &ImageInfo, nullptr, &DepthImages[i]);

            VkMemoryRequirements MemoryRequirements;
            vkGetImageMemoryRequirements(Device, DepthImages[i], &MemoryRequirements);

            AllocationInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            AllocationInfo.pNext = nullptr;
            AllocationInfo.memoryTypeIndex = FindMemoryTypeIndex(
                PhysicalDevice,
                MemoryRequirements.memoryTypeBits, 
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                PhysicalDeviceMemoryProperties

            );
            AllocationInfo.allocationSize = MemoryRequirements.size;

            if(
                vkAllocateMemory(
                    Device,
                    &AllocationInfo,
                    nullptr,
                    &DepthImagesMemory[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to allocate VkDeviceMemory of VkImage in depth resources!");

            if(
                vkBindImageMemory(
                    Device,
                    DepthImages[i],
                    DepthImagesMemory[i],
                    0
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to bind VkDeviceMemory in depth resources!");

            ImageViewInfo.image = DepthImages[i];

            if(
                vkCreateImageView(
                    Device,
                    &ImageViewInfo,
                    nullptr,
                    &DepthImagesViews[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkImageView in depth resources!");

        }

    }  

    void TecmaSwapchain::CreateFramebuffers(
        const VkDevice &Device,
        const TecmaVkSwapchainSupport &SwapchainSupport
    )   {
        Framebuffers.resize(SwapchainImages.size());

        VkFramebufferCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.renderPass = RenderPass;
        Info.width = SwapchainSupport.Capabilities.currentExtent.width;
        Info.height = SwapchainSupport.Capabilities.currentExtent.height;
        Info.layers = 1;
        
        for(int i = 0; i < Framebuffers.size(); i++)    {
            std::array<VkImageView, 2> Attachment = { SwapchainImagesViews[i], DepthImagesViews[i]};

            Info.pAttachments = Attachment.data();
            Info.attachmentCount = static_cast<uint32_t>(Attachment.size());

            if(
                vkCreateFramebuffer(
                    Device,
                    &Info,
                    nullptr,
                    &Framebuffers[i]
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkFramebuffer!");

        }

    }

};