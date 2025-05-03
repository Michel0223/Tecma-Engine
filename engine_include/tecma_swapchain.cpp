#include "tecma_swapchain.hpp"

namespace __TECMA__ {
    __SWAPCHAIN__::__SWAPCHAIN__(
        const VkDevice &__device__, 
        const __SWAPCHAIN_SUPPORT__ &__support__
    )  {
        __create_swapchain__(__device__, __support__);
        __create_swapchain_images_views__(__device__, __support__);
        __create_render_pass__(__device__, __support__);
        __create_synchronization_objects__(__device__);
        __create_depth_resources__(__device__, __support__);
        __create_frame_buffer__(__device__, __support__);

    }

    __SWAPCHAIN__::~__SWAPCHAIN__() {

    }

    void __SWAPCHAIN__::__create_swapchain__(
        const VkDevice &__device__,
        const __SWAPCHAIN_SUPPORT__ &__support__
    ) {
        VkSwapchainCreateInfoKHR __swapchain_info__{};

        __swapchain_info__.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        __swapchain_info__.pNext = nullptr;
        __swapchain_info__.flags = 0;
        __swapchain_info__.presentMode = __support__.__present_mode__;
        __swapchain_info__.clipped = VK_FALSE;
        __swapchain_info__.imageArrayLayers = 1;
        __swapchain_info__.imageExtent = __support__.__capabilities__.currentExtent;
        __swapchain_info__.minImageCount = __support__.__capabilities__.minImageCount + 1;
        __swapchain_info__.preTransform = __support__.__capabilities__.currentTransform;
        __swapchain_info__.imageFormat = __support__.__surface_format__.format;
        __swapchain_info__.imageColorSpace = __support__.__surface_format__.colorSpace;
        __swapchain_info__.compositeAlpha = __get_supported_composite_alpha__(__support__.__capabilities__.supportedCompositeAlpha);
        __swapchain_info__.oldSwapchain = VK_NULL_HANDLE;
        __swapchain_info__.queueFamilyIndexCount = 1;
        __swapchain_info__.pQueueFamilyIndices = &__support__.__queue_family_index__;
        __swapchain_info__.surface = __support__.__surface__;
        __swapchain_info__.imageUsage = __support__.__capabilities__.supportedUsageFlags;
        __swapchain_info__.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;

        __vulkan_status_messenger__(
            vkCreateSwapchainKHR(__device__, &__swapchain_info__, nullptr, &__swapchain__),
            VK_OBJECT_TYPE_SWAPCHAIN_KHR,
            __swapchain__,
            __CREATE__
        );

    }

    void __SWAPCHAIN__::__create_swapchain_images_views__(
        const VkDevice &__device__,
        const __SWAPCHAIN_SUPPORT__ &__support__
    ) {
        uint32_t __image_count__ = 0;

        __vulkan_status_messenger__(
            vkGetSwapchainImagesKHR(__device__, __swapchain__, &__image_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __GET__
        );

        __swapchain_images__.resize(__image_count__);

        __vulkan_status_messenger__(
            vkGetSwapchainImagesKHR(__device__, __swapchain__, &__image_count__, __swapchain_images__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __swapchain_images__.data(),
            __GET__
        );

        VkImageViewCreateInfo __view_info__{};

        __view_info__.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        __view_info__.pNext = nullptr;
        __view_info__.flags = 0;
        __view_info__.viewType = VK_IMAGE_VIEW_TYPE_2D;
        __view_info__.format = __support__.__surface_format__.format;
        __view_info__.components.r = VK_COMPONENT_SWIZZLE_R;
        __view_info__.components.g = VK_COMPONENT_SWIZZLE_G;
        __view_info__.components.b = VK_COMPONENT_SWIZZLE_B;
        __view_info__.components.a = VK_COMPONENT_SWIZZLE_A;
        __view_info__.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        __view_info__.subresourceRange.baseArrayLayer = 0;
        __view_info__.subresourceRange.layerCount = 1;
        __view_info__.subresourceRange.baseMipLevel = 0;
        __view_info__.subresourceRange.levelCount = 1;

        __swapchain_images_views__.resize(__image_count__);
        uint32_t index = 0;

        for(auto &image : __swapchain_images__) {
            __view_info__.image = image;

            __vulkan_status_messenger__(
                vkCreateImageView(__device__, &__view_info__, nullptr, &__swapchain_images_views__[index]),
                VK_OBJECT_TYPE_IMAGE_VIEW,
                __swapchain_images_views__[index],
                __CREATE__
            );

            index++;

        }

    }

    void __SWAPCHAIN__::__create_render_pass__(
        const VkDevice &__device__,
        const __SWAPCHAIN_SUPPORT__ &__support__
    ) {
        VkAttachmentReference __color_reference__{};
        VkAttachmentReference __depth_reference__{};
        VkSubpassDescription __subpass__{};
        VkSubpassDependency __dependency__{};
        VkAttachmentDescription __attachment__[2];
        VkRenderPassCreateInfo __render_pass_info__{};

        __color_reference__.attachment = 0;
        __color_reference__.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        __depth_reference__.attachment = 1;
        __depth_reference__.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        __subpass__.colorAttachmentCount = 1;
        __subpass__.inputAttachmentCount = 0;
        __subpass__.preserveAttachmentCount = 0;
        __subpass__.pResolveAttachments = nullptr;
        __subpass__.pPreserveAttachments = nullptr;
        __subpass__.pInputAttachments = nullptr;
        __subpass__.pColorAttachments = &__color_reference__;
        __subpass__.pDepthStencilAttachment = &__depth_reference__;
        __subpass__.flags = 0;
        __subpass__.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;

        __dependency__.srcSubpass = VK_SUBPASS_EXTERNAL;
        __dependency__.dstSubpass = 0;
        __dependency__.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        __dependency__.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        __dependency__.srcAccessMask = 0;
        __dependency__.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        __dependency__.dependencyFlags = 0;

        __attachment__[0].flags = 0;
        __attachment__[0].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        __attachment__[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        __attachment__[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        __attachment__[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        __attachment__[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        __attachment__[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        __attachment__[0].format = __support__.__surface_format__.format;
        __attachment__[0].samples =  VK_SAMPLE_COUNT_1_BIT;

        __attachment__[1].flags = 0;
        __attachment__[1].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        __attachment__[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        __attachment__[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        __attachment__[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        __attachment__[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        __attachment__[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        __attachment__[1].format = __support__.__depth_format__;
        __attachment__[1].samples =  VK_SAMPLE_COUNT_1_BIT;

        __render_pass_info__.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        __render_pass_info__.pNext = nullptr;
        __render_pass_info__.flags = 0;
        __render_pass_info__.attachmentCount = sizeof(__attachment__) / sizeof(VkAttachmentDescription);
        __render_pass_info__.dependencyCount = sizeof(__dependency__) / sizeof(VkSubpassDependency);
        __render_pass_info__.subpassCount = sizeof(__subpass__) / sizeof(VkSubpassDescription);
        __render_pass_info__.pAttachments = __attachment__;
        __render_pass_info__.pDependencies = &__dependency__;
        __render_pass_info__.pSubpasses = &__subpass__;
        
        __vulkan_status_messenger__(
            vkCreateRenderPass(__device__, &__render_pass_info__, nullptr, &__render_pass__),
            VK_OBJECT_TYPE_RENDER_PASS,
            __render_pass__,
            __CREATE__
        );

    }

    void __SWAPCHAIN__::__create_synchronization_objects__(
        const VkDevice &__device__
    ) {
        __image_available_semaphores__.resize(__swapchain_images__.size());
        __render_finished_semaphores__.resize(__swapchain_images__.size());
        __fences_in_flight__.resize(__swapchain_images__.size());
        __images_in_flight__.resize(__swapchain_images__.size(), VK_NULL_HANDLE);

        VkSemaphoreCreateInfo __semaphore_info__{};
        VkFenceCreateInfo __fence_info__{};

        __semaphore_info__.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        __semaphore_info__.pNext = nullptr;
        __semaphore_info__.flags = 0;

        __fence_info__.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        __fence_info__.pNext = nullptr;
        __fence_info__.flags = 0;

        for(int i = 0; i < __swapchain_images__.size(); i++)    {
            __vulkan_status_messenger__(
                vkCreateSemaphore(__device__, &__semaphore_info__, nullptr, &__image_available_semaphores__[i]),
                VK_OBJECT_TYPE_SEMAPHORE,
                __image_available_semaphores__[i],
                __CREATE__
            );

            __vulkan_status_messenger__(
                vkCreateSemaphore(__device__, &__semaphore_info__, nullptr, &__render_finished_semaphores__[i]),
                VK_OBJECT_TYPE_SEMAPHORE,
                __render_finished_semaphores__[i],
                __CREATE__
            );

            __vulkan_status_messenger__(
                vkCreateFence(__device__, &__fence_info__, nullptr, &__fences_in_flight__[i]),
                VK_OBJECT_TYPE_FENCE,
                __fences_in_flight__[i],
                __CREATE__
            );

        }

    }

    void __SWAPCHAIN__::__create_depth_resources__(
        const VkDevice &__device__,
        const __SWAPCHAIN_SUPPORT__ &__support__
    ) {
        VkImageCreateInfo __image_info__{};
        VkImageViewCreateInfo __image_view_info__{};

        __depth_images__.resize(__swapchain_images__.size());
        __depth_images_memory__.resize(__swapchain_images__.size());
        __depth_images_views__.resize(__swapchain_images__.size());

        __image_info__.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        __image_info__.pNext = nullptr;
        __image_info__.flags = 0;
        __image_info__.format = __support__.__depth_format__;
        __image_info__.arrayLayers = 1;
        __image_info__.imageType = VK_IMAGE_TYPE_2D;
        __image_info__.pQueueFamilyIndices = &__support__.__queue_family_index__;
        __image_info__.queueFamilyIndexCount = 1;
        __image_info__.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        __image_info__.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        __image_info__.mipLevels = 1;
        __image_info__.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        __image_info__.samples = VK_SAMPLE_COUNT_1_BIT;
        __image_info__.extent.width = __support__.__capabilities__.currentExtent.width;
        __image_info__.extent.height = __support__.__capabilities__.currentExtent.height;
        __image_info__.extent.depth = 1;
        __image_info__.tiling = VK_IMAGE_TILING_OPTIMAL;

        __image_view_info__.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        __image_view_info__.pNext = nullptr;
        __image_view_info__.flags = 0;
        __image_view_info__.format = __support__.__depth_format__;
        __image_view_info__.viewType = VK_IMAGE_VIEW_TYPE_2D;
        __image_view_info__.components.r = VK_COMPONENT_SWIZZLE_R;
        __image_view_info__.components.g = VK_COMPONENT_SWIZZLE_G;
        __image_view_info__.components.b = VK_COMPONENT_SWIZZLE_B;
        __image_view_info__.components.a = VK_COMPONENT_SWIZZLE_A;
        __image_view_info__.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        __image_view_info__.subresourceRange.baseArrayLayer = 0;
        __image_view_info__.subresourceRange.layerCount = 1;
        __image_view_info__.subresourceRange.baseMipLevel = 0;
        __image_view_info__.subresourceRange.levelCount = 1;

        for(int i = 0; i < __swapchain_images__.size(); i++)    {
            VkMemoryRequirements __requirements__{};
            VkMemoryAllocateInfo __alloc_info__{};
            
            __vulkan_status_messenger__(
                vkCreateImage(__device__, &__image_info__, nullptr, &__depth_images__[i]),
                VK_OBJECT_TYPE_IMAGE,
                __depth_images__[i],
                __CREATE__
            );

            vkGetImageMemoryRequirements(__device__, __depth_images__[i], &__requirements__);
            
            __alloc_info__.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            __alloc_info__.pNext = nullptr;
            __alloc_info__.allocationSize = __requirements__.size; 
            __alloc_info__.memoryTypeIndex = __find_memory_type__(
                __requirements__.memoryTypeBits,
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                __support__.__memory_properties__
            );

            __vulkan_status_messenger__(
                vkAllocateMemory(__device__, &__alloc_info__, nullptr, &__depth_images_memory__[i]),
                VK_OBJECT_TYPE_DEVICE_MEMORY,
                __depth_images_memory__[i],
                __ALLOCATE__
            );

            __vulkan_status_messenger__(
                vkBindImageMemory(__device__, __depth_images__[i], __depth_images_memory__[i], 0),
                VK_OBJECT_TYPE_IMAGE,
                __depth_images__[i],
                __BIND__
            );

            __image_view_info__.image = __depth_images__[i];

            __vulkan_status_messenger__(
                vkCreateImageView(__device__, &__image_view_info__, nullptr, &__depth_images_views__[i]),
                VK_OBJECT_TYPE_IMAGE,
                __depth_images_views__[i],
                __CREATE__
            );

        }

    }

    void __SWAPCHAIN__::__create_frame_buffer__(
        const VkDevice &__device__,
        const __SWAPCHAIN_SUPPORT__ &__support__
    ) {
        VkFramebufferCreateInfo __frame_buffer_info__{};

        __frame_buffers__.resize(__swapchain_images__.size());

        __frame_buffer_info__.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        __frame_buffer_info__.pNext = nullptr;
        __frame_buffer_info__.flags = 0;
        __frame_buffer_info__.renderPass = __render_pass__;
        __frame_buffer_info__.layers = 1;
        __frame_buffer_info__.width = __support__.__capabilities__.currentExtent.width;
        __frame_buffer_info__.height = __support__.__capabilities__.currentExtent.height;

        for(int i = 0; i < __swapchain_images__.size(); i++)    {
            std::array<VkImageView, 2> __attachments__ = { __swapchain_images_views__[i], __depth_images_views__[i] };

            __frame_buffer_info__.pAttachments = __attachments__.data();
            __frame_buffer_info__.attachmentCount = static_cast<uint32_t>(__attachments__.size());

            __vulkan_status_messenger__(
                vkCreateFramebuffer(__device__, &__frame_buffer_info__, nullptr, &__frame_buffers__[i]),
                VK_OBJECT_TYPE_FRAMEBUFFER,
                __frame_buffers__[i],
                __CREATE__
            );

        }

    }

    VkCompositeAlphaFlagBitsKHR __SWAPCHAIN__::__get_supported_composite_alpha__(VkCompositeAlphaFlagsKHR __flags__)   {
        if(__flags__ & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) { return VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; }
        else if(__flags__ & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) { return VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR; }
        else if(__flags__ & VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR) { return VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR; }
        else if(__flags__ & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) { return VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR; }
        else { return VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; }

    }

}