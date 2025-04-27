#include "tecma_engine_swapchain.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA_ENGINE_SWAPCHAIN__::__TECMA_ENGINE_SWAPCHAIN__(__TECMA_VK_SWAPCHAIN_PARAMETERS__ _swapchain_parameters) {
        __swapchain_components__.__parameters__ = _swapchain_parameters;

    }

    __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &__TECMA_ENGINE_SWAPCHAIN__::__get_swapchain_components__() { return __swapchain_components__; }

}

/*

namespace __TECMA_ENGINE__  {
    tecma_engine_swapchain::tecma_engine_swapchain(std::unique_ptr<tecma_engine_device> &_device)    {
        create_swapchain(_device);
        create_image_views(_device);
        create_renderpass(_device);
        create_depth_resources(_device);
        create_framebuffers(_device);
        create_sync_objects(_device);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_SWAPCHAIN);

    }

    const VkSwapchainKHR &tecma_engine_swapchain::get_swapchain() const { return _swapchain; }
    const VkRenderPass &tecma_engine_swapchain::get_renderpass() const { return _renderpass; }
    const VkFramebuffer &tecma_engine_swapchain::get_framebuffer(int index) const { return _framebuffers[index]; }
    int tecma_engine_swapchain::get_image_count() { return swapchain_images.size(); }

    void tecma_engine_swapchain::clean_swapchain_class(std::unique_ptr<tecma_engine_device> &_device)    {
        for(int i = 0; i < MAX_FRAME_IN_FLIGHT; i++) {
            vkDestroySemaphore(_device->get_device(), image_available_semaphores[i], nullptr);
            vkDestroySemaphore(_device->get_device(), render_finished_semaphores[i], nullptr);
            vkDestroyFence(_device->get_device(), fences_in_flight[i], nullptr);

        }

        for(int i = 0; i < _framebuffers.size(); i++)
            vkDestroyFramebuffer(_device->get_device(), _framebuffers[i], nullptr);
        
        for(int i = 0; i < depth_images.size(); i++) {
            vkDestroyImage(_device->get_device(), depth_images[i], nullptr);
            vkDestroyImageView(_device->get_device(), depth_images_views[i], nullptr);
            vkFreeMemory(_device->get_device(), depth_images_memory[i], nullptr);

        }

        vkDestroyRenderPass(_device->get_device(), _renderpass, nullptr);
        vkDestroySwapchainKHR(_device->get_device(), _swapchain, nullptr);

        for(int i = 0; i < swapchain_images_views.size(); i++) 
            vkDestroyImageView(_device->get_device(), swapchain_images_views[i], nullptr);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_SWAPCHAIN);


    }

    void tecma_engine_swapchain::recreate_swapchain(std::unique_ptr<tecma_engine_device> &_device)  {
        vkDeviceWaitIdle(_device->get_device());

        for(int i = 0; i < MAX_FRAME_IN_FLIGHT; i++) {
            vkDestroySemaphore(_device->get_device(), image_available_semaphores[i], nullptr);
            vkDestroySemaphore(_device->get_device(), render_finished_semaphores[i], nullptr);
            vkDestroyFence(_device->get_device(), fences_in_flight[i], nullptr);

        }

        for(int i = 0; i < swapchain_images_views.size(); i++) 
            vkDestroyImageView(_device->get_device(), swapchain_images_views[i], nullptr);

        for(int i = 0; i < _framebuffers.size(); i++)
            vkDestroyFramebuffer(_device->get_device(), _framebuffers[i], nullptr);

            for(int i = 0; i < depth_images.size(); i++) {
                vkDestroyImage(_device->get_device(), depth_images[i], nullptr);
                vkDestroyImageView(_device->get_device(), depth_images_views[i], nullptr);
                vkFreeMemory(_device->get_device(), depth_images_memory[i], nullptr);
    
        }

        vkDestroyRenderPass(_device->get_device(), _renderpass, nullptr);
            
        VkSwapchainCreateInfoKHR _swapchain_info{};

        VkSwapchainKHR new_swapchain;

        _swapchain_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        _swapchain_info.pNext = nullptr;
        _swapchain_info.flags = 0;
        _swapchain_info.oldSwapchain = _swapchain;
        _swapchain_info.clipped = VK_FALSE;
        _swapchain_info.imageExtent = _device->get_capabilities().currentExtent;
        _swapchain_info.minImageCount = _device->get_capabilities().minImageCount;
        _swapchain_info.imageColorSpace = _device->get_format().colorSpace;
        _swapchain_info.imageFormat = _device->get_format().format; 

        if(_device->get_graphics_index() != _device->get_present_index())    {
            std::vector<uint32_t> queue_family_indices = {_device->get_graphics_index(), _device->get_compute_index(), _device->get_raytracing_index()};
            
            _swapchain_info.pQueueFamilyIndices = _device->get_queue_family_indices().data();
            _swapchain_info.queueFamilyIndexCount = static_cast<uint32_t>(_device->get_queue_family_indices().size());
            _swapchain_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;


        }    
        else    {
            _swapchain_info.pQueueFamilyIndices = nullptr;
            _swapchain_info.queueFamilyIndexCount = 0;
            _swapchain_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            
        }
        _swapchain_info.surface = _device->get_surface();
        _swapchain_info.imageArrayLayers = 1;
        _swapchain_info.presentMode = _device->get_present_mode();
        _swapchain_info.preTransform = _device->get_capabilities().currentTransform;
        _swapchain_info.imageUsage =  VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        _swapchain_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

        tecma_engine_status_messenger::vulkan_component_status(_swapchain, vkCreateSwapchainKHR(_device->get_device(), &_swapchain_info, nullptr, &new_swapchain), VK_OBJECT_TYPE_SWAPCHAIN_KHR, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
    
        vkDestroySwapchainKHR(_device->get_device(), _swapchain, nullptr);

        _swapchain = new_swapchain;

        swapchain_images.clear();
        swapchain_images_views.clear();
        _framebuffers.clear();
        image_available_semaphores.clear();
        render_finished_semaphores.clear();
        fences_in_flight.clear();
        images_in_flight.clear();

        create_image_views(_device);
        create_renderpass(_device);
        create_depth_resources(_device);
        create_framebuffers(_device);
        create_sync_objects(_device);

    }

    VkFormat tecma_engine_swapchain::find_depth_format(std::unique_ptr<tecma_engine_device> &_device, std::vector<VkFormat> depth_formats, VkImageTiling tiling, VkFormatFeatureFlags features)   {
        VkFormatProperties properties;
        int index = 0;
        for (auto& format : depth_formats) {
            vkGetPhysicalDeviceFormatProperties(_device->get_physical_device(), format, &properties);
        
            if (tiling == VK_IMAGE_TILING_LINEAR && (properties.linearTilingFeatures & features) == features) {
              return format;
            } else if (
                tiling == VK_IMAGE_TILING_OPTIMAL && (properties.optimalTilingFeatures & features) == features) {
              return format;
            }
        }

        throw std::runtime_error("Nie udalo sie znalezc odpowiedniego depth formatu!");

    }

    VkResult tecma_engine_swapchain::acquire_next_swapchain_image(std::unique_ptr<tecma_engine_device> &_device, uint32_t *image_index) {
        uint64_t timeout = 100000000;
        
        vkWaitForFences(_device->get_device(), 1, &fences_in_flight[current_frame], VK_TRUE, timeout);
        
        VkResult result = vkAcquireNextImageKHR(_device->get_device(), _swapchain, timeout, image_available_semaphores[current_frame], VK_NULL_HANDLE, image_index);
      
        return result;
    }

    void tecma_engine_swapchain::create_swapchain(std::unique_ptr<tecma_engine_device> &_device)  {
        VkSwapchainCreateInfoKHR _swapchain_info{};

        _swapchain_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        _swapchain_info.pNext = nullptr;
        _swapchain_info.flags = 0;
        _swapchain_info.oldSwapchain = VK_NULL_HANDLE;
        _swapchain_info.clipped = VK_FALSE;
        _swapchain_info.imageExtent = _device->get_capabilities().currentExtent;
        _swapchain_info.minImageCount = _device->get_capabilities().minImageCount;
        _swapchain_info.imageColorSpace = _device->get_format().colorSpace;
        _swapchain_info.imageFormat = _device->get_format().format; 

        if(_device->get_graphics_index() != _device->get_present_index())    {
            std::vector<uint32_t> queue_family_indices = {_device->get_graphics_index(), _device->get_compute_index(), _device->get_raytracing_index()};
            
            _swapchain_info.pQueueFamilyIndices = _device->get_queue_family_indices().data();
            _swapchain_info.queueFamilyIndexCount = static_cast<uint32_t>(_device->get_queue_family_indices().size());
            _swapchain_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;


        }    
        else    {
            _swapchain_info.pQueueFamilyIndices = nullptr;
            _swapchain_info.queueFamilyIndexCount = 0;
            _swapchain_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            
        }
        _swapchain_info.surface = _device->get_surface();
        _swapchain_info.imageArrayLayers = 1;
        _swapchain_info.presentMode = _device->get_present_mode();
        _swapchain_info.preTransform = _device->get_capabilities().currentTransform;
        _swapchain_info.imageUsage =  VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        _swapchain_info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        
        tecma_engine_status_messenger::vulkan_component_status(_swapchain, vkCreateSwapchainKHR(_device->get_device(), &_swapchain_info, nullptr, &_swapchain), VK_OBJECT_TYPE_SWAPCHAIN_KHR, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }

    void tecma_engine_swapchain::create_image_views(std::unique_ptr<tecma_engine_device> &_device)  {
        uint32_t image_count = 0;

        if(vkGetSwapchainImagesKHR(_device->get_device(), _swapchain, &image_count, nullptr) != VK_SUCCESS) 
            throw std::runtime_error("Nie udalo uzyskac sie VkImage!");

        if(image_count == 0)
            throw std::runtime_error("Ilosc VkImage dla VkSwapchainKHR wynosi 0!");
        
        swapchain_images.resize(image_count);

        if(vkGetSwapchainImagesKHR(_device->get_device(), _swapchain, &image_count, swapchain_images.data()) != VK_SUCCESS) 
            throw std::runtime_error("Nie udalo uzyskac sie VkImage!");

        VkImageViewCreateInfo image_view_info{};

        image_view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        image_view_info.pNext = nullptr;
        image_view_info.flags = 0;
        image_view_info.format = _device->get_format().format;
        image_view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        image_view_info.components.r = VK_COMPONENT_SWIZZLE_R;
        image_view_info.components.g = VK_COMPONENT_SWIZZLE_G;
        image_view_info.components.b = VK_COMPONENT_SWIZZLE_B;
        image_view_info.components.a = VK_COMPONENT_SWIZZLE_A;
        image_view_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT; 
        image_view_info.subresourceRange.baseMipLevel = 0; 
        image_view_info.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS; 
        image_view_info.subresourceRange.baseArrayLayer = 0; 
        image_view_info.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;

        int index = 0;

        swapchain_images_views.resize(swapchain_images.size());

        for(auto& image : swapchain_images) {
            image_view_info.image = image;

            tecma_engine_status_messenger::vulkan_component_status(swapchain_images_views[index], vkCreateImageView(_device->get_device(), &image_view_info, nullptr, &swapchain_images_views[index]), VK_OBJECT_TYPE_IMAGE_VIEW, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

            index++;

        }

    }

    void tecma_engine_swapchain::create_renderpass(std::unique_ptr<tecma_engine_device> &_device)   {
        VkRenderPassCreateInfo renderpass_info{};
        VkAttachmentDescription attachment{};
        VkAttachmentReference depth_attachment_reference{};
        VkSubpassDependency dependency{};
        VkAttachmentReference color_attachment_reference{};
        VkAttachmentDescription depth_attachment{};
        VkSubpassDescription subpass{};

        depth_attachment.format = find_depth_format(_device, {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT}, VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
        depth_attachment.samples = VK_SAMPLE_COUNT_1_BIT;
        depth_attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depth_attachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depth_attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        depth_attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depth_attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depth_attachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        depth_attachment_reference.attachment = 1;
        depth_attachment_reference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        attachment.format = _device->get_format().format;
        attachment.samples = VK_SAMPLE_COUNT_1_BIT;  
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE; 
        attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED; 
        attachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        attachment.flags = 0;

        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0; 
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependency.srcAccessMask = 0; 
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
        dependency.dependencyFlags = 0;

        color_attachment_reference.attachment = 0;
        color_attachment_reference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS; 
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &color_attachment_reference;
        subpass.pDepthStencilAttachment = &depth_attachment_reference; 
        subpass.inputAttachmentCount = 0;
        subpass.pInputAttachments = nullptr;
        subpass.pResolveAttachments = nullptr;
        subpass.preserveAttachmentCount = 0;
        subpass.pPreserveAttachments = nullptr;

        std::vector<VkAttachmentDescription> attachments = {attachment, depth_attachment};

        renderpass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderpass_info.pNext = nullptr;
        renderpass_info.flags = 0;
        renderpass_info.pAttachments = attachments.data();
        renderpass_info.attachmentCount = static_cast<uint32_t>(attachments.size());
        renderpass_info.pDependencies = &dependency;
        renderpass_info.dependencyCount = 1;
        renderpass_info.pSubpasses = &subpass;
        renderpass_info.subpassCount = 1;

        tecma_engine_status_messenger::vulkan_component_status(_renderpass, vkCreateRenderPass(_device->get_device(), &renderpass_info, nullptr, &_renderpass), VK_OBJECT_TYPE_RENDER_PASS, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }

    void tecma_engine_swapchain::create_framebuffers(std::unique_ptr<tecma_engine_device> &_device) {
        VkFramebufferCreateInfo framebuffer_info{};
        _framebuffers.resize(swapchain_images.size());

        framebuffer_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebuffer_info.pNext = nullptr;
        framebuffer_info.flags = 0;
        framebuffer_info.renderPass = _renderpass;
        framebuffer_info.width = static_cast<uint32_t>(_device->get_capabilities().currentExtent.width);
        framebuffer_info.height = static_cast<uint32_t>(_device->get_capabilities().currentExtent.height);
        framebuffer_info.layers = 1;

        for(int i = 0; i < _framebuffers.size(); i++)   {
            std::array<VkImageView, 2> attachments = {swapchain_images_views[i], depth_images_views[i]};

            framebuffer_info.pAttachments = attachments.data();
            framebuffer_info.attachmentCount = static_cast<uint32_t>(attachments.size());

            tecma_engine_status_messenger::vulkan_component_status(_framebuffers[i], vkCreateFramebuffer(_device->get_device(), &framebuffer_info, nullptr, &_framebuffers[i]), VK_OBJECT_TYPE_FRAMEBUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

        }

    }    

    void tecma_engine_swapchain::create_depth_resources(std::unique_ptr<tecma_engine_device> &_device)  {
        depth_images.resize(swapchain_images.size());
        depth_images_views.resize(swapchain_images.size());
        depth_images_memory.resize(swapchain_images.size());

        VkImageCreateInfo image_info{};
        VkImageViewCreateInfo image_view_info{};

        VkFormat depth_format = find_depth_format(_device, {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT}, VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);

        image_view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        image_view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
        image_view_info.format = depth_format;
        image_view_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        image_view_info.subresourceRange.baseMipLevel = 0;
        image_view_info.subresourceRange.levelCount = 1;
        image_view_info.subresourceRange.baseArrayLayer = 0;
        image_view_info.subresourceRange.layerCount = 1;

        image_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        image_info.imageType = VK_IMAGE_TYPE_2D;
        image_info.extent.width = _device->get_capabilities().currentExtent.width;
        image_info.extent.height = _device->get_capabilities().currentExtent.height;
        image_info.extent.depth = 1;
        image_info.mipLevels = 1;
        image_info.arrayLayers = 1;
        image_info.format = depth_format;
        image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
        image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        image_info.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        image_info.samples = VK_SAMPLE_COUNT_1_BIT;
        image_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        image_info.flags = 0;

        for(int i = 0; i < depth_images.size(); i++)    {
            _device->create_image_with_info(image_info, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, depth_images[i], depth_images_memory[i]);

            image_view_info.image = depth_images[i];

            tecma_engine_status_messenger::vulkan_component_status(depth_images_views[i], vkCreateImageView(_device->get_device(), &image_view_info, nullptr, &depth_images_views[i]), VK_OBJECT_TYPE_IMAGE_VIEW, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

        }

    }

    void tecma_engine_swapchain::create_sync_objects(std::unique_ptr<tecma_engine_device> &_device) {
        image_available_semaphores.resize(MAX_FRAME_IN_FLIGHT);
        render_finished_semaphores.resize(MAX_FRAME_IN_FLIGHT);
        fences_in_flight.resize(MAX_FRAME_IN_FLIGHT);
        images_in_flight.resize(swapchain_images_views.size(), VK_NULL_HANDLE);

        VkSemaphoreCreateInfo semaphore_info{};
        VkFenceCreateInfo fence_info{};

        semaphore_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphore_info.pNext = nullptr;
        semaphore_info.flags = 0;

        fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence_info.pNext = nullptr;
        fence_info.flags = 0;

        for(int i = 0; i < MAX_FRAME_IN_FLIGHT; i++) {
            tecma_engine_status_messenger::vulkan_component_status(image_available_semaphores[i], vkCreateSemaphore(_device->get_device(), &semaphore_info, nullptr, &image_available_semaphores[i]), VK_OBJECT_TYPE_SEMAPHORE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
            tecma_engine_status_messenger::vulkan_component_status(render_finished_semaphores[i], vkCreateSemaphore(_device->get_device(), &semaphore_info, nullptr, &render_finished_semaphores[i]), VK_OBJECT_TYPE_SEMAPHORE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
            tecma_engine_status_messenger::vulkan_component_status(fences_in_flight[i], vkCreateFence(_device->get_device(), &fence_info, nullptr, &fences_in_flight[i]), VK_OBJECT_TYPE_FENCE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

        }

    }

    VkResult tecma_engine_swapchain::submit_command_buffers(std::unique_ptr<tecma_engine_device> &_device, const VkCommandBuffer *buffers, uint32_t *image_index) {
        if(images_in_flight[*image_index] != VK_NULL_HANDLE) 
        tecma_engine_status_messenger::vulkan_component_status(images_in_flight[*image_index], vkWaitForFences(_device->get_device(), 1, &images_in_flight[*image_index], VK_TRUE, UINT64_MAX), VK_OBJECT_TYPE_FENCE, tecma_engine_status_messenger::VK_FUNCTION_MODE_WAIT);
      
        images_in_flight[*image_index] = fences_in_flight[current_frame];
    
        VkSwapchainKHR _swapchains[] = {_swapchain};
        VkPresentInfoKHR present_info{};
        VkSemaphore signal_semaphores[] = {render_finished_semaphores[current_frame]};
        VkSubmitInfo submit_info{};
        VkSemaphore wait_semaphores[] = {image_available_semaphores[current_frame]};
        VkPipelineStageFlags wait_stages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        
        submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit_info.waitSemaphoreCount = 1;
        submit_info.pWaitSemaphores = wait_semaphores;
        submit_info.pWaitDstStageMask = wait_stages;
        submit_info.commandBufferCount = 1;
        submit_info.pCommandBuffers = buffers;
        submit_info.signalSemaphoreCount = 1;
        submit_info.pSignalSemaphores = signal_semaphores;
    
        tecma_engine_status_messenger::vulkan_component_status(fences_in_flight[current_frame], vkResetFences(_device->get_device(), 1, &fences_in_flight[current_frame]), VK_OBJECT_TYPE_FENCE, tecma_engine_status_messenger::VK_FUNCTION_MODE_RESET);
        tecma_engine_status_messenger::vulkan_component_status(_device->get_graphics_queue(), vkQueueSubmit(_device->get_graphics_queue(), 1, &submit_info, fences_in_flight[current_frame]), VK_OBJECT_TYPE_QUEUE, tecma_engine_status_messenger::VK_FUNCTION_MODE_SUBMIT); 
        
        present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        present_info.waitSemaphoreCount = 1;
        present_info.pWaitSemaphores = signal_semaphores;
        present_info.swapchainCount = 1;
        present_info.pSwapchains = _swapchains;
        present_info.pImageIndices = image_index;
    
        auto result = vkQueuePresentKHR(_device->get_graphics_queue(), &present_info);
    
        tecma_engine_status_messenger::vulkan_component_status(_device->get_graphics_queue(), result, VK_OBJECT_TYPE_QUEUE, tecma_engine_status_messenger::VK_FUNCTION_MODE_PRESENT);

        current_frame = (current_frame + 1) % MAX_FRAME_IN_FLIGHT;
    
        return result;
    }

};*/