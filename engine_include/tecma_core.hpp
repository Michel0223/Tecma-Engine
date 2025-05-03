#ifndef TECMA_CORE_HPP
#define TECMA_CORE_HPP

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

namespace __TECMA__ {
    #define __APPLICATION_NAME__ "Tecma App"
    #define __ENGINE_NAME__ "Tecma Engine"
    #define __MAX_FRAMES_IN_FLIGHT__ 2
    #define __VERTEX_BINDING__ 0

    enum __TECMA_ERROR_FLAG_BITS__  {
        __ERROR_FAILED_GLFW_INIT__ = 0,
        __ERROR_FAILED_CREATION_GLFW_WINDOW__ = 1 << 1,
        __ERROR_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__ = 1 << 2,
        __ERROR_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__ = 1 << 3,
        __ERROR_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__ = 1 << 4,
        __ERROR_QUEUE_FAMILY_COUNT_IS_ZERO__ = 1 << 5,
        __ERROR_THERE_IS_NO_QUEUE_FAMILY_CREATE_INFO__ = 1 << 6,
        __ERROR_FAILED_CREATION_OF_DEVICE_CLASS__ = 1 << 7,

    };

    enum __VULKAN_FUNCTION_FLAGS__  {
        __CREATE__ = 0,
        __ENUMERATE__ = 1,
        __GET__ = 2,
        __DESTROY__ = 3,
        __BIND__ = 4,
        __MAP__ = 5,
        __ALLOCATE__ = 6,
    };

    enum __PIPELINE_TYPE_FLAGS__  {
        __GRAPHICS__ = 0,
        __COMPUTE__ = 1,
        __RAY_TRACING__ = 2,

    };

    enum __PIPELINE_BLEND_SETTINGS_FLAGS__  {
        __DEFAULT__ = 0,
        __DRUNK__ = 1,
        __NEAR_DEATH__ = 2,

    };

    enum __DEPTH_STENCIL_FLAGS__    {
        __NO_STENCIL_AND_NO_DEPTH_ENABLED__ = 0,
        __NO_STENCIL_AND_DEPTH_ENABLED__ = 1,
        __STENCIL_AND_NO_DEPTH_ENABLED__ = 2,
        __STENCIL_AND_DEPTH_ENABLED__ = 3,

    };

    enum __MSAA_SETTINGS__  {
        __NO_MSAA__ = 0,
        __2x_MSAA__ = 1,
        __4x_MSAA__ = 2,
        __8x_MSAA__ = 3,
        __16x_MSAA__ = 4,
        __32x_MSAA__ = 5,
        __64x_MSAA__ = 6,

    };

    struct __VERTEX__   {
        glm::vec3 __position__;
        glm::vec2 __uv_cords__;
        glm::vec3 __normal__;

    };

    struct __POLYGON__  {
        __VERTEX__ __v1__;
        __VERTEX__ __v2__;
        __VERTEX__ __v3__;

    };

    void __vulkan_status_messenger__(
        VkResult __result__, 
        VkObjectType __type__, 
        void* __object_pointer__, 
        __VULKAN_FUNCTION_FLAGS__ __flag__
    );

    void __error_messenger__(
        __TECMA_ERROR_FLAG_BITS__ __error__
    );

    VkFormat __find_depth_format__(
        VkPhysicalDevice __physical_device__
    );

    uint32_t __find_memory_type__(
        uint32_t __type_filter__, 
        VkMemoryPropertyFlags __properties__, 
        VkPhysicalDeviceMemoryProperties __memory_properties__
    );

    struct __SWAPCHAIN_SUPPORT__    {
        VkPresentModeKHR __present_mode__;
        VkSurfaceKHR __surface__;
        const VkSurfaceFormatKHR __surface_format__ = VkSurfaceFormatKHR{
            .format = VK_FORMAT_B8G8R8A8_UNORM,
            .colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
        };
        VkFormat __depth_format__;
        VkSurfaceCapabilitiesKHR __capabilities__;
        uint32_t __queue_family_index__;
        VkPhysicalDeviceMemoryProperties __memory_properties__;
    };

    struct __GRAPHICS_PIPELINE_COMPONENTS__ {
        void* __p_next__;
        VkPipelineCreateFlags __flags__;   
        VkPipeline __base_pipeline_handle__;
        uint32_t __base_pipeline_index__;
        uint32_t __subpass__;
        VkPipelineColorBlendStateCreateInfo __color_blend_state_info__;         // blur info
        VkPipelineDepthStencilStateCreateInfo __depth_stencil_state_info__;     // depth tests
        VkPipelineDynamicStateCreateInfo __dynamic_state_info__;                // dynamic info
        VkPipelineInputAssemblyStateCreateInfo __input_assembly_state_info__;   // input info
        VkPipelineMultisampleStateCreateInfo __multisample_state_info__;        // msaa info
        VkPipelineRasterizationStateCreateInfo __rasterization_state_info__;    // shape rasterization    
        VkPipelineTessellationStateCreateInfo __tessellation_state_info__;      // type of shape rendered
        VkPipelineVertexInputStateCreateInfo __vertex_input_state_info__;       // type of input settings
        VkPipelineViewportStateCreateInfo __viewport_state_info__;              // viewport i scissor

        void __init_components__(
            const VkPipeline &__base_handle__,
            uint32_t __base_index__,
            uint32_t __pipeline_subpass__,
            __PIPELINE_BLEND_SETTINGS_FLAGS__ __blend_flag__,
            __DEPTH_STENCIL_FLAGS__ __depth_stencil_flag__,
            std::vector<VkDynamicState> __dynamic_states__,
            VkPrimitiveTopology __topology__,
            __MSAA_SETTINGS__ __MSAA_FLAG__
        );

        private:

            void __create_blend_state__(
                __PIPELINE_BLEND_SETTINGS_FLAGS__ __flag__
            );

            void __create_depth_stencil__(
                __DEPTH_STENCIL_FLAGS__ __flag__
            );

            void __create_dynamic_state__(
                const std::vector<VkDynamicState> &__dynamic_states__
            );

            void __create_input_assembly_state__(
                VkPrimitiveTopology __topology__
            );

            void __create_multisample_state__(
                __MSAA_SETTINGS__ __msaa__
            );

            std::vector<VkVertexInputAttributeDescription> __init_attributes__();
            std::vector<VkVertexInputBindingDescription> __init_bindings__();

            void __create_vertex_input_state__();

    };

    struct __PIPELINE_SUPPORT__ {
        void* __pipeline_p_next__;
        VkPipelineCreateFlags __pipeline_flags__;

        size_t __cache_initial_size__;
        const void* __cache_initial_data__;

        std::vector<VkPushConstantRange> __ranges__;
        std::vector<VkDescriptorPoolSize> __pool_sizes__;
        std::vector<VkDescriptorSetLayoutBinding> __desc_sets_layout_bindings__;

    };

    struct __CAMERA_UNIFORM_BUFFER__    {
        glm::mat4 model;
        glm::mat4 view;
        glm::mat4 projection;

    };

};

#endif