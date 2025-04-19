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
#include <stdexcept>
#include <memory>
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
    typedef enum __TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__  {
        __TECMA_ENGINE_DEVICE_PURPOSE_GRAPHICS__ = 0,

    };

    typedef enum __TECMA_ENGINE_WINDOW_FLAGS__    {
        __TECMA_ENGINE_USING_MULTIPLE_WINDOWS__ = 0,
        __TECMA_ENGINE_SINGLE_WINDOW__ = 1,

    };

    typedef enum __TECMA_ENGINE_WINDOW_SETTINGS_FLAGS__    {
        __TECMA_ENGINE_WINDOW_RESIZABLE__ = 0,
        __TECMA_ENGINE_WINDOW_FULLSCREEN__ = 1,
        __TECMA_ENGINE_WINDOW_ADAPTABLE__ = 2,
        __TECMA_ENGINE_WINDOW_DOMINANT__ = 3,

    };

    typedef enum __TECMA_ENGINE_GPU_USAGE_FLAGS__ {
        __TECMA_ENGINE_USING_MANY_GRAPHIC_DEVICES__ = 0,
        __TECMA_ENGINE_USING_SINGLE_GPU__ = 1,
    
    };

    typedef enum __TECMA_ENGINE_PRESENT_MODE_FLAGS__    {
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_MAILBOX__ = 0,
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_IMMEDIATE_KHR__ = 1,
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_FIFO_RELAXED_KHR__ = 2,
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR__ = 3,
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR__ = 4,
        __TECMA_ENGINE_ASK_FOR_PRESENT_MODE_FIFO_LATEST_READY_EXT__ = 5,
        __TECMA_ENGINE_PRESENT_MODE_DONT_CARE__ = 6,

    };

    typedef enum __TECMA_ENGINE_WARNING_FLAGS__ {
        __TECMA_ENGINE_CANT_ADD_MORE_THAN_CURRENT_PHYSICAL_DEVICES_COUNT__ = 0,
        __TECMA_ENGINE_CORE_ALREADY_INICIATED__ = 1,

    };

    typedef enum __TECMA_ENGINE_ERROR_FLAGS__   {
        __TECMA_GLFW_FAILED_INIT__ = -6,
        __TECMA_GLFW_FAILED_WINDOW_CREATION__ = -5,
        __TECMA_GLFW_NO_INSTANCE_EXTENSIONS__ = -4,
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
        __TECMA_VK_REQUESTED_PRESENT_MODE_NOT_SUPPORTED__ = 11,
        __TECMA_VK_REQUESTED_SURFACE_FORMAT_NOT_SUPPORTED__ = 12,
        __TECMA_VK_NO_PRESENT_MODE_PRESENT__ = 13,
        __TECMA_VK_NO_SURFACE_FORMAT_PRESENT__ = 14,
        __TECMA_VK_FAILED_TO_GET_PHYSICAL_DEVICE_CAPABILITES__ = 15,
        __TECMA_VK_FAILED_TO_GET_SWAPCHAIN_IMAGES__ = 16,
        __TECMA_VK_NO_SWAPCHAIN_IMAGES_PRESENT__ = 17,
        __TECMA_VK_FAILED_TO_CREATE_IMAGE_VIEW__ = 18,
        __TECMA_VK_NO_QUEUE_FAMILY_PROPERTIES__ = 19,

    };

    class __TECMA_ENGINE_CORE__ {
        public:
            __TECMA_ENGINE_CORE__();

            void __init_core__();
            void __add_device__(__TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ flags, VkDevice &device, uint32_t &_current_device_count);

        private:

            #define __ENGINE_NAME__ "TECMA ENGINE"
            #define __APPLICATION_NAME__ "TECMA APPLICATION"

            #if defined(__WIN32) || defined(__WIN64)
                const std::vector<const char*> _instance_extensions = {VK_KHR_WIN32_SURFACE_EXTENSION_NAME, VK_KHR_SURFACE_EXTENSION_NAME}; 
            #elif defined(__linux__)
               const std::vector<const char*> _instance_extensions = {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_XLIB_SURFACE_EXTENSION_NAME};
            #endif

            #ifdef NDEBUG
                bool __validation_layers__ = false;
            #else
                #define __VK_INSTANCE_LAYERS__ "VK_LAYER_KHRONOS_validation"

                void __check_for_validation_layers__();

                std::vector<const char*> __validation_layers__ = {__VK_INSTANCE_LAYERS__};
                bool __validation_layers_enabled__ = true;
            #endif

            std::optional<bool> __core_iniciated__ = false;

            typedef struct __TECMA_ENGINE_PIPELINE_SUPPORT___   {
                VkPipelineDynamicStateCreateInfo dynamic_state_create_info{};
                std::vector<VkVertexInputAttributeDescription> attribute_description;
                VkVertexInputBindingDescription binding_description;
                VkPipelineVertexInputStateCreateInfo vertex_input_info{};
                VkPipelineInputAssemblyStateCreateInfo input_assembly{};
                VkPipelineViewportStateCreateInfo viewport_state{};
                VkPipelineRasterizationStateCreateInfo rasterizer{};
                VkPipelineMultisampleStateCreateInfo multisampling{};
                VkPipelineColorBlendAttachmentState color_blend_attachment{};
                VkPipelineColorBlendStateCreateInfo color_blending{};
                VkPipelineDepthStencilStateCreateInfo depth_stencil_state{};
                VkPipelineTessellationStateCreateInfo tessellation{};
        
            };

            // VkSurfaceCapabilitiesKHR

            typedef struct __TECMA_ENGINE_SWAPCHAIN_SUPPORT__   {
                VkSurfaceFormatKHR _surface_format;
                uint32_t _min_image_count;
                uint32_t _image_array_layers;
                VkExtent2D _window_extent;
                VkSharingMode _sharing_mode;
                VkPresentModeKHR _present_mode;
                VkImageUsageFlags _image_usage_flags;
                VkSurfaceTransformFlagBitsKHR _tranform;
                VkBool32 _is_clipped;
                VkCompositeAlphaFlagBitsKHR _composite_alpha;

            };

            std::vector<const char*> __required_instance_extensions__;
            std::vector<const char*> __required_device_extensions__;

            VkApplicationInfo __application_info__;
            std::vector<VkPhysicalDevice> __engine_available_devices__;

            void __create_window__(int _width, int _height, const char* _title, GLFWwindow* _window);
            void __check_for_required_instance_extensions__();
            void __create_instance__(VkInstance &_instance, void* _p_next, VkInstanceCreateFlags _flags);
            void __create_window_surface(VkSurfaceKHR &_surface, VkInstance &_instance, GLFWwindow* _window, void* _p_next, VkInstanceCreateFlags _flags);
            void __pick_physical_device__(VkPhysicalDevice &_physical_device, VkInstance &_instance);
            void __check_for_device_required_extensions__(VkPhysicalDevice &_physical_device); 
            std::vector<VkDeviceQueueCreateInfo> __get_queues_create_infos__(const VkPhysicalDevice &_physical_device, __TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ &_flags);
            void __create_device__(VkDevice &_device, VkPhysicalDevice &_physical_device, VkPhysicalDeviceFeatures &_physical_device_features, std::vector<VkDeviceQueueCreateInfo> &_queues_create_info, void* _p_next, VkInstanceCreateFlags _flags);
            void __create_comand_pool__(VkDevice &_device, VkCommandPool &_commandpool, void* _p_next, VkCommandPoolCreateFlags &_flags, uint32_t &_queue_family_index);
            VkSurfaceFormatKHR __get_surface_format__(VkPhysicalDevice &_physical_device, VkSurfaceFormatKHR &_requested_surface_format, VkSurfaceKHR &_surface);
            VkPresentModeKHR __get_present_mode__(VkPhysicalDevice &_physical_device, VkPresentModeKHR &_requested_present_mode, VkSurfaceKHR &_surface);
            __TECMA_ENGINE_SWAPCHAIN_SUPPORT__ __create_swapchain_support__(VkPhysicalDevice &_physical_device, VkPresentModeKHR &_requested_present_mode, VkSurfaceFormatKHR &_requested_surface_format, VkSurfaceKHR &_surface, uint32_t &_image_array_layers, VkSharingMode &_sharing_mode, VkImageUsageFlags &_image_usage_flags, VkBool32 &_is_clipped, VkCompositeAlphaFlagBitsKHR &_composite_alpha);
            void __create_swapchain__(VkDevice &_device, VkSwapchainKHR &_current_swapchain, void* _p_next, VkInstanceCreateFlags _flags, VkSurfaceKHR &_surface, VkSwapchainKHR &_old_swapchain, std::vector<uint32_t> &_queue_family_indices, __TECMA_ENGINE_SWAPCHAIN_SUPPORT__ &_swapchain_support); 
            void __create_swapchain_image_views__(VkDevice &_device, VkSwapchainKHR &_swapchain, void* _p_next, VkImageViewCreateFlags &_flags, VkFormat &_image_format, VkImageSubresourceRange &_subresource_range, VkComponentMapping &_components, VkImageViewType &_image_view_type, std::vector<VkImage> &_images, std::vector<VkImageView> &_images_views);

            void __error_messenger__(__TECMA_ENGINE_ERROR_FLAGS__ flag, void* _pointer_to_failure);
            void __warning_messenger__(__TECMA_ENGINE_WARNING_FLAGS__ flag);

            VkResult __outcome__;

    };

    extern const PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR;

    typedef std::vector<const char*> __TECMA_ENGINE_REQUIRED_INSTANCE_EXTENSIONS__;
    typedef std::vector<const char*> __TECMA_ENGINE_AVAILABLE_INSTANCE_EXTENSIONS__;
    typedef std::vector<const char*> __TECMA_ENGINE_AVAILABLE_DEVICE_EXTENSIONS__;

    typedef struct __TECMA_ENGINE_CAMERA_UNIFORM_BUFFER__;
    typedef struct __TECMA_ENGINE_POLYGON__;
    typedef struct __TECMA_ENGINE_POLYGON_INDICES__;

};

#endif
