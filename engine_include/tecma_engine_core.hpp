#ifndef TECMA_ENGINE_CORE_HPP
#define TECMA_ENGINE_CORE_HPP

#if defined(__WIN32) || defined(__WIN64)
    #include <windows.h>
    #include <vulkan/vulkan.h>
    #include <vulkan/vulkan_win32.h>

    #define VK_USE_PLATFORM_WIN32_KHR
    #define GLFW_INCLUDE_VULKAN

    #include <GLFW/glfw3.h>

    #define GLFW_EXPOSE_NATIVE_WIN32

    #include <GLFW/glfw3native.h>
#elif defined(__linux__)
    #define GLFW_INCLUDE_VULKAN
    #define VK_USE_PLATFORM_XLIB_KHR
    #define GLFW_EXPOSE_NATIVE_X11

    #include <GLFW/glfw3.h>
    #include <GLFW/glfw3native.h>
    #include <X11/Xlib.h>
    #include <vulkan/vulkan.h>
    #include <vulkan/vulkan_xlib.h>
#endif

#include <string>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <memory>
#include <algorithm>
#include <assert.h>
#include <stdexcept>
#include <array>
#include <thread>
#include <atomic>
#include <sstream>
#include <optional>

#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace __TECMA_ENGINE__  { 
    #define __TECMA_ENGINE_WARNING_MESSAGE_COLOR__ "\033[38;2;255;130;0m"
    #define __TECMA_ENGINE_ERROR_MESSAGE_COLOR__ "\033[38;2;255;0;0m"

    // purpose of device like you can assign roles to gpu but not sure if thats needed

    enum __TECMA_ENGINE_DEVICE_PURPOSE_FLAG_BITS__ : uint32_t {
        __TECMA_ENGINE_DEVICE_PURPOSE_GRAPHICS__ = 1 << 0,
        __TECMA_ENGINE_DEVICE_PURPOSE_COMPUTE__ = 1 << 1,
        __TECMA_ENGINE_DEVICE_PURPOSE_TRANSFER__ = 1 << 2,
        __TECMA_ENGINE_DEVICE_PURPOSE_SPARSE_BINDING__ = 1 << 3,
        __TECMA_ENGINE_DEVICE_PURPOSE_PROTECTED__ = 1 << 4,
        __TECMA_ENGINE_DEVICE_PURPOSE_VIDEO_DECODE__ = 1 << 5,
        __TECMA_ENGINE_DEVICE_PURPOSE_VIDEO_ENCODE__ = 1 << 6,
        __TECMA_ENGINE_DEVICE_PURPOSE_OPTICAL_FLOW__ = 1 << 7,
        __TECMA_ENGINE_DEVICE_PURPOSE_MICROMAP_BUILD__ = 1 << 8,
        __TECMA_ENGINE_DEVICE_PURPOSE_ACCELERATION_STRUCTURE_BUILD__ = 1 << 9,
        __TECMA_ENGINE_DEVICE_PURPOSE_ALL_COMPATIBLE__ =
            __TECMA_ENGINE_DEVICE_PURPOSE_GRAPHICS__ | 
            __TECMA_ENGINE_DEVICE_PURPOSE_COMPUTE__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_TRANSFER__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_SPARSE_BINDING__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_PROTECTED__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_VIDEO_DECODE__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_VIDEO_ENCODE__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_OPTICAL_FLOW__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_MICROMAP_BUILD__ |
            __TECMA_ENGINE_DEVICE_PURPOSE_ACCELERATION_STRUCTURE_BUILD__,

    };

    // telling engine if you want one or more windows prob gonna set some limit here

    enum __TECMA_ENGINE_WINDOW_FLAGS__    {
        __TECMA_ENGINE_USING_MULTIPLE_WINDOWS__ = 0,
        __TECMA_ENGINE_SINGLE_WINDOW__ = 1,

    };

    // if you want to force window on top make it resizable and shit

    enum __TECMA_ENGINE_WINDOW_SETTINGS_FLAGS__    {
        __TECMA_ENGINE_WINDOW_RESIZABLE__ = 0,
        __TECMA_ENGINE_WINDOW_FULLSCREEN__ = 1,
        __TECMA_ENGINE_WINDOW_ADAPTABLE__ = 2,
        __TECMA_ENGINE_WINDOW_DOMINANT__ = 3,

    };

    // if you are using one or more devices probably gonna delete in further development

    enum __TECMA_ENGINE_GPU_USAGE_FLAGS__ {
        __TECMA_ENGINE_USING_MANY_GRAPHIC_DEVICES__ = 0,
        __TECMA_ENGINE_USING_SINGLE_GPU__ = 1,
    
    };

    // vert, frag, comp, geom and shit you will use for the engine

    enum __TECMA_ENGINE_SHADERS_FLAGS__ {
        

    };

    // warning flags and shit

    enum __TECMA_ENGINE_WARNING_FLAGS__ {
        __TECMA_ENGINE_CANT_ADD_MORE_THAN_CURRENT_PHYSICAL_DEVICES_COUNT__ = 0,
        __TECMA_ENGINE_CORE_ALREADY_INICIATED__ = 1,
        __TECMA_VK_REQUESTED_PRESENT_MODE_NOT_SUPPORTED__ = 2,
        __TECMA_VK_REQUESTED_SURFACE_FORMAT_NOT_SUPPORTED__ = 3,

    };

    // error flags and shit

    enum __TECMA_ENGINE_ERROR_FLAGS__   {
        __TECMA_GLFW_FAILED_INIT__ = -5,
        __TECMA_GLFW_FAILED_WINDOW_CREATION__ = -4,
        __TECMA_VK_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__ = -3,
        __TECMA_VK_VALIDATION_LAYERS_NOT_SUPPORTED__ = -2,
        __TECMA_VK_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__ = -1,
        __TECMA_VK_NO_INSTANCE_EXTENSIONS__ = 0,
        __TECMA_VK_FAILED_CREATION_OF_INSTANCE__ = 1,
        __TECMA_VK_FAILED_CREATION_OF_SURFACE__ = 2,
        __TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__ = 3,
        __TECMA_VK_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__ = 4,
        __TECMA_VK_NO_DEVICE_EXTENSIONS_PRESENT__ = 5,
        __TECMA_VK_FAILED_CREATION_OF_DEVICE__ = 6,
        __TECMA_VK_FAILED_CREATION_OF_COMMAND_POOL__ = 7,
        __TECMA_VK_FAILED_CREATION_OF_SWAPCHAIN__ = 8,
        __TECMA_VK_FAILED_RECREATION_OF_SWAPCHAIN__ = 9,
        __TECMA_VK_FAILED_DESTRUCTION_OF_SWAPCHAIN__ = 10,
        __TECMA_VK_NO_PRESENT_MODE_PRESENT__ = 11,
        __TECMA_VK_NO_SURFACE_FORMAT_PRESENT__ = 12,
        __TECMA_VK_FAILED_TO_GET_PHYSICAL_DEVICE_CAPABILITES__ = 13,
        __TECMA_VK_FAILED_TO_GET_SWAPCHAIN_IMAGES__ = 14,
        __TECMA_VK_NO_SWAPCHAIN_IMAGES_PRESENT__ = 15,
        __TECMA_VK_FAILED_TO_CREATE_IMAGE_VIEW__ = 16,
        __TECMA_VK_NO_QUEUE_FAMILY_PROPERTIES__ = 17,
        __TECMA_VK_FAILED_TO_GET_SURFACE_SUPPORT__ = 18,
        __TECMA_VK_FAILED_TO_GET_QUEUES_CREATE_INFOS__ = 19,
        __TECMA_VK_COMPOSITE_ALPHA_NOT_RECOGNIZED__ = 20,
        __TECMA_VK_FAILED_CREATION_OF_RENDER_PASS__ = 21,
        __TECMA_VK_FAILED_CREATION_OF_IMAGE__ = 22,
        __TECMA_VK_FAILED_CREATION_OF_IMAGE_VIEW__ = 23,
        __TECMA_VK_FAILED_MEMORY_ALLOCATION__ = 24,
        __TECMA_VK_FAILED_IMAGE_MEMORY_BINDING__ = 25,
        __TECMA_VK_FAILED_CREATION_OF_FRAME_BUFFER__ = 26,
        __TECMA_VK_FAILED_CREATION_OF_FENCE__ = 27,
        __TECMA_VK_FAILED_CREATION_OF_SEMAPHORE__ = 28,

    };

    // status flags and shit

    enum __TECMA_ENGINE_STATUS_FLAGS__   {
        __TECMA_GLFW_WINDOW_CREATED_WITH_SUCCESS__ = 0,
        __TECMA_VK_INSTANCE_CREATED_WITH_SUCCESS__ = 1,
        #if defined(__WIN32) || (__WIN64) 
            __TECMA_VK_WIN32_SURFACE_CREATED_WITH_SUCCESS__ = 2,
        #elif defined(__linux__)
            __TECMA_VK_XLIB_SURFACE_CREATED_WITH_SUCCESS__ = 2,
        #endif
        __TECMA_VK_DEVICE_CREATED_WITH_SUCCESS__ = 3,
        __TECMA_VK_COMMAND_POOL_CREATED_WITH_SUCCESS__ = 4,
        __TECMA_VK_SWAPCHAIN_CREATED_WITH_SUCCESS__ = 5,
        __TECMA_VK_SWAPCHAIN_IMAGE_VIEW_CREATED_WITH_SUCCESS__ = 6,
        __TECMA_VK_QUEUE_GRAPHICS_GOT_WITH_SUCCESS__ = 7,
        __TECMA_VK_QUEUE_COMPUTE_GOT_WITH_SUCCESS__ = 8,
        __TECMA_VK_QUEUE_TRANSFER_GOT_WITH_SUCCESS__ = 9,
        __TECMA_VK_RENDER_PASS_CREATED_WITH_SUCCESS__ = 10,
        __TECMA_VK_DEPTH_IMAGE_CREATED_WITH_SUCCESS__ = 11,
        __TECMA_VK_DEPTH_IMAGE_VIEW_CREATED_WITH_SUCCESS__ = 12,
        __TECMA_VK_IMAGE_MEMORY_BINDED_WITH_SUCCESS__ = 13,
        __TECMA_VK_MEMORY_ALLOCATED_WITH_SUCCESS__ = 14,
        __TECMA_VK_FRAME_BUFFER_CREATED_WITH_SUCCESS__ = 15,
        __TECMA_VK_FENCE_CREATED_WITH_SUCCESS__ = 16,
        __TECMA_VK_SEMAPHORE_CREATED_WITH_SUCCESS__ = 17,

    };

    struct __TECMA_ENGINE_CAMERA_UNIFORM_BUFFER__   {
        glm::mat4 __model__;
        glm::mat4 __view__;
        glm::mat4 __projection__;

    };

    struct __TECMA_ENGINE_POLYGON__ {
        glm::vec3 __position__;
        glm::vec3 __color__;

    };

    struct __TECMA_ENGINE_POLYGON_INDICES__ {
        uint16_t __i1__;
        uint16_t __i2__;
        uint16_t __i3__;

    };

    struct __TECMA_GLFW_WINDOW_PARAMETERS__ {
        int __width__;
        int __height__;
        const char* __title__;
        __TECMA_ENGINE_WINDOW_FLAGS__ __flags__;
        __TECMA_ENGINE_WINDOW_SETTINGS_FLAGS__ __window_settings_flags__;
        
    };

    struct __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__  {
        __TECMA_GLFW_WINDOW_PARAMETERS__ __parameters__;
        GLFWwindow* __window__;
        VkSurfaceKHR __surface__;

    };

    struct __TECMA_VK_DEVICE_PARAMETERS__   {
        __TECMA_ENGINE_DEVICE_PURPOSE_FLAG_BITS__ __purpose__;
        __TECMA_ENGINE_GPU_USAGE_FLAGS__ __device_flags__;
        void* __p_next__;
        VkDeviceCreateFlags __create_flags__;
        void* __command_pool_p_next__;
        VkCommandPoolCreateFlags __command_pool_create_flags__;

    };

    struct __TECMA_VK_DEVICE_CREATION_COMPONENTS__  {
        __TECMA_VK_DEVICE_PARAMETERS__ __parameters__;
        VkDevice __device__;
        VkPhysicalDevice __physical_device__;
        VkPhysicalDeviceFeatures __physical_device_features__;
        std::vector<VkDeviceQueueCreateInfo> __device_queue_create_infos__;
        std::vector<VkCommandPool> __command_pool__;

        VkQueue __graphics_queue__;
        VkQueue __compute_queue__;
        VkQueue __transfer_queue__;
        
        uint32_t __graphics_queue_index__ = -1;
        uint32_t __compute_queue_index__ = -1;
        uint32_t __transfer_queue_index__ = -1;
        
        std::vector<uint32_t> __queue_family_indices__;

    };

    struct __TECMA_VK_COMPUTE_PIPELINE_CREATION_COMPONENTS__   {
        VkPipeline __pipeline__;
        VkPipelineLayout __pipeline_layout__;
        VkPipelineCache __pipeline_cache__;

        VkDescriptorPool __descriptor_pool__;
        std::vector<VkDescriptorPoolSize> __pool_sizes__;
        std::vector<VkDescriptorSet> __descriptor_sets__;
        std::vector<VkDescriptorSetLayout> __descriptor_sets_layouts__;

        std::vector<VkCommandBuffer> __command_buffers__;

        VkCommandBufferBeginInfo __command_buffers_begin_info__;
        VkRenderPassBeginInfo __render_pass_begin_info__;

        VkRect2D scissors;
        VkViewport viewport;

    };

    struct __TECMA_VK_GRAPHICS_PIPELINE_CREATION_COMPONENTS__   {
        VkPipelineDynamicStateCreateInfo dynamic_state_create_info{};
        std::vector<VkVertexInputAttributeDescription> attribute_description;
        std::vector<VkVertexInputBindingDescription> binding_description;
        VkPipelineVertexInputStateCreateInfo vertex_input_info{};
        VkPipelineInputAssemblyStateCreateInfo input_assembly{};
        VkPipelineViewportStateCreateInfo viewport_state{};
        VkPipelineRasterizationStateCreateInfo rasterizer{};
        VkPipelineMultisampleStateCreateInfo multisampling{};
        VkPipelineColorBlendAttachmentState color_blend_attachment{};
        VkPipelineColorBlendStateCreateInfo color_blending{};
        VkPipelineDepthStencilStateCreateInfo depth_stencil_state{};
        VkPipelineTessellationStateCreateInfo tessellation{};

        VkPipeline __pipeline__;
        VkPipelineLayout __pipeline_layout__;
        VkPipelineCache __pipeline_cache__;

        VkDescriptorPool __descriptor_pool__;
        std::vector<VkDescriptorPoolSize> __pool_sizes__;
        std::vector<VkDescriptorSet> __descriptor_sets__;
        std::vector<VkDescriptorSetLayout> __descriptor_sets_layouts__;

        std::vector<VkCommandBuffer> __command_buffers__;

        VkCommandBufferBeginInfo __command_buffers_begin_info__;
        VkRenderPassBeginInfo __render_pass_begin_info__;

        VkRect2D scissors;
        VkViewport viewport;

    };

    struct __TECMA_VK_RENDERER_CREATION_COMPONENTS__    {
        __TECMA_VK_GRAPHICS_PIPELINE_CREATION_COMPONENTS__ _graphics_pipeline_components;
        __TECMA_VK_COMPUTE_PIPELINE_CREATION_COMPONENTS__ _compute_pipeline_components;

    };

    struct __TECMA_VK_SWAPCHAIN_PARAMETERS__    {
        VkPresentModeKHR __requested_present_mode__ = VK_PRESENT_MODE_FIFO_KHR;
        VkSurfaceFormatKHR __requested_surface_format__ = VkSurfaceFormatKHR{.format = VK_FORMAT_B8G8R8A8_UNORM, .colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
        VkBool32 __is_clipped__;
        VkCompositeAlphaFlagsKHR __requested_composite_alpha__;
        void* __p_next__;
        VkSwapchainCreateFlagsKHR __flags__;

    };

    struct __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__   {
        __TECMA_VK_SWAPCHAIN_PARAMETERS__ __parameters__;
        VkSwapchainKHR __current_swapchain__ = VK_NULL_HANDLE;
        std::vector<VkFramebuffer> __framebuffers__;
        std::vector<VkImage> __swapchain_images__;
        std::vector<VkImageView> __swapchain_images_views__;
        std::vector<VkImage> __depth_images__;
        std::vector<VkImageView> __depth_images_views__;
        std::vector<VkDeviceMemory> __depth_images_memory__;
        std::vector<VkSemaphore> __image_available_semaphores__;
        std::vector<VkSemaphore> __render_finished_semaphores__;
        std::vector<VkFence> __fences_in_flight__;
        std::vector<VkFence> __images_in_flight__;
        VkRenderPass __render_pass__;
        uint32_t __min_image_count__;
        const uint32_t __image_array_layers__ = 1;
        uint32_t __current_frame__ = 0;
        VkExtent2D __swapchain_extent__;
        VkSharingMode __sharing_mode__;
        const VkImageUsageFlags __image_usage_flags__ = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        VkCompositeAlphaFlagBitsKHR __composite_alpha__;
        VkSurfaceCapabilitiesKHR __capabilities__;
        VkSurfaceTransformFlagBitsKHR __tranform__;
        const VkComponentMapping __swapchain_image_views_component_mapping__ = VkComponentMapping{.r = VK_COMPONENT_SWIZZLE_R, .g = VK_COMPONENT_SWIZZLE_G, .b = VK_COMPONENT_SWIZZLE_B, .a = VK_COMPONENT_SWIZZLE_A};
        const VkImageSubresourceRange __swapchain_image_views_subresource_range__ = VkImageSubresourceRange{.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .baseMipLevel = 0, .levelCount = 1, .baseArrayLayer = 0, .layerCount = 1};

    };

    class __TECMA_ENGINE_CORE__ {
        public:
            __TECMA_ENGINE_CORE__();

            void __init_core__(
                __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, 
                __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
                __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, 
                __TECMA_VK_RENDERER_CREATION_COMPONENTS__ &_renderer_components
            );
            void __add_device__(
                __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
                __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
            );

        private:

            #define __ENGINE_NAME__ "TECMA ENGINE"
            #define __APPLICATION_NAME__ "TECMA APPLICATION"

            #if defined(__WIN32) || defined(__WIN64)
                const std::vector<const char*> __required_instance_extensions__ = {VK_KHR_WIN32_SURFACE_EXTENSION_NAME, VK_KHR_SURFACE_EXTENSION_NAME}; 
                void __create_window_surface__(
                    __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, 
                    void* _p_next, 
                    VkWin32SurfaceCreateFlagsKHR _flags
                );
            #elif defined(__linux__)
                const std::vector<const char*> __required_instance_extensions__ = {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_XLIB_SURFACE_EXTENSION_NAME};
                void __create_window_surface__(
                    __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, 
                    void* _p_next, 
                    VkXlibSurfaceCreateFlagsKHR _flags
                );    
            #endif

            #ifdef NDEBUG
                bool __validation_layers__ = false;
            #else
                #define __VK_INSTANCE_LAYERS__ "VK_LAYER_KHRONOS_validation"

                void __check_for_validation_layers__();

                std::vector<const char*> __validation_layers__ = {__VK_INSTANCE_LAYERS__};
                bool __validation_layers_enabled__ = true;
            #endif

            std::vector<const char*> __required_device_extensions__ = { VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME, VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_DESCRIPTOR_UPDATE_TEMPLATE_EXTENSION_NAME, VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME };

            VkApplicationInfo __application_info__;
            VkInstance __instance__;
            std::vector<VkPhysicalDevice> __engine_available_devices__;
            int __engine_used_devices__ = 0;
            static constexpr const int __MAX_FRAMES_IN_FLIGHT__ = 2;

    void __create_window__(
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
    );
    void __check_for_required_instance_extensions__();
    void __create_instance__(
        void* _p_next, 
        VkInstanceCreateFlags _flags
    );
    void __get_all_physical_devices__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__
    );
    void __assign_available_physical_device__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__
    );
    void __check_for_device_required_extensions__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__
    ); 
    void __get_queues_create_infos__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
    );
    void __create_device__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__
    );
    void __create_command_pool__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        VkCommandPool &_comand_pool, 
        void* _p_next, 
        VkCommandPoolCreateFlags &_flags, 
        uint32_t &_queue_family_index
    );
    void __get_surface_format__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, 
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
    );
    void __get_present_mode__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, 
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
    );
    void __get_composite_alpha__(
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components
    );
    void __create_swapchain_support__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, 
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components
    );
    void __create_swapchain__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    ); 
    void __create_swapchain_image_views__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    VkFormat __find_depth_format__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkFormat> _depth_formats, 
        VkImageTiling _tiling, 
        VkFormatFeatureFlags _features
    );
    uint32_t __find_memory_type__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        uint32_t type_filter, 
        VkMemoryPropertyFlags properties
    );
    void __create_render_pass__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __create_depth_resources__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __create_frame_buffers__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __create_sync_objects__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
            
    VkDescriptorSetLayoutBinding __create__descriptor_sets_layouts_bindings__(
        VkDescriptorType _type, 
        VkShaderStageFlags _shader_stage_flags, 
        uint32_t _binding
    );
    void __create_descriptor_sets_layouts__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkDescriptorSet> &__descriptor_sets__, 
        std::vector<VkDescriptorPoolSize> &__pool_sizes__,
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__,          
        VkDescriptorType _type, 
        VkShaderStageFlags _shader_stage_flags, 
        uint32_t _binding
    );
    void __create_descriptor_pool__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        VkDescriptorPool &__descriptor_pool__,
        std::vector<VkDescriptorSet> &__descriptor_sets__, 
        std::vector<VkDescriptorPoolSize> &__pool_sizes__,
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__
    );
    void __create_pipeline_cache__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        VkPipelineCache &__pipeline_cache__
    );
    void __create_pipeline_layout__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__,
        VkPipelineLayout &__pipeline_layout__
    );
            
    void __create_graphics_pipeline__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_GRAPHICS_PIPELINE_CREATION_COMPONENTS__ &_graphics_pipeline_components, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __create_compute_pipeline__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_COMPUTE_PIPELINE_CREATION_COMPONENTS__ &_compute_pipeline_components, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
            
    void __push_descriptor_set__();
            
    void __acquire_next_swapchain_image__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __create_command_buffers__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkCommandBuffer> &__command_buffers__,
        VkCommandPool & __command_pool__
    );
    void __record_command_buffers__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support
    );
    void __submit_command_buffers__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support, 
        const VkCommandBuffer *_commandbuffer, 
        VkQueue &_present_queue
    );

    void __error_messenger__(
        __TECMA_ENGINE_ERROR_FLAGS__ flag, 
        void* _pointer_to_failure
    );
    void __warning_messenger__(
        __TECMA_ENGINE_WARNING_FLAGS__ flag
    );
    void __status_messenger__(
        __TECMA_ENGINE_STATUS_FLAGS__ flag
    );

    VkResult __outcome__;

    };

    extern const PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR;

};

#endif
