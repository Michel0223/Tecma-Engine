#ifndef TECMA_ENGINE_STATUS_MESSENGER_HPP
#define TECMA_ENGINE_STATUS_MESSENGER_HPP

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
    #include <X11/Xlib.h>
    #include <vulkan/vulkan.h>
    #include <vulkan/vulkan_xlib.h>

    #define VK_USE_PLATFORM_XLIB_KHR 
    #define GLFW_INCLUDE_VULKAN

    #include <GLFW/glfw3.h>

    #define GLFW_EXPOSE_NATIVE_XLIB

    #include <GLFW/glfw3native.h>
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

#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace tecma_engine  {
    namespace tecma_engine_status_messenger {
        typedef enum tecma_result   {
            TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS = 0,
            TECMA_ENGINE_COMPONENT_CREATED_WITH_FAILURE = -1,
            TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS = 1,
            TECMA_ENGINE_COMPONENT_DESTROY_WITH_FAILURE = -2,

        } tecma_result;

        typedef enum tecma_object_type  {
            TECMA_OBJECT_TYPE_DEVICE = 0,
            TECMA_OBJECT_TYPE_SWAPCHAIN = 1,
            TECMA_OBJECT_TYPE_PIPELINE = 2,
            TECMA_OBJECT_TYPE_RENDERER = 3,
            TECMA_OBJECT_TYPE_SHADERS = 4,
            TECMA_OBJECT_TYPE_WINDOW = 5,
            TECMA_OBJECT_TYPE_OBJECT = 6,
            TECMA_OBJECT_TYPE_BUFFER = 7,
            TECMA_OBJECT_TYPE_CAMERA = 8,
            TECMA_OBJECT_TYPE_CORE = 9,

        } tecma_object_type;

        // sekcja vulkana

        typedef enum VkFunctionMode   {
            VK_FUNCTION_MODE_CREATE = 0,
            VK_FUNCTION_MODE_ALLOCATE = 1,
            VK_FUNCTION_MODE_BIND = 2,
            VK_FUNCTION_MODE_BEGIN = 3,
            VK_FUNCTION_MODE_END = 4,
            VK_FUNCTION_MODE_MAP = 5,
            VK_FUNCTION_MODE_WAIT = 6,
            VK_FUNCTION_MODE_RESET = 7,
            VK_FUNCTION_MODE_SUBMIT = 8,
            VK_FUNCTION_MODE_PRESENT = 9,

        } VkFunctionMode;

        extern PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR;
        extern struct tecma_engine_messenger_status_messages STATUS_MESSENGER_MESSAGES;
        extern struct tecma_engine_messenger_status_types STATUS_MESSENGER_TYPES;
        
        /*
        struct tecma_engine_messenger_status_messages {
            static constexpr const char* CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";     // zielony
            static constexpr const char* BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // niebieski
            static constexpr const char* ALLOCATED = "\033[38;2;0;255;223m[ \033[38;2;255;165;0mALLOCATED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";   // pomaranczowy
            static constexpr const char* MAPPED = "\033[38;2;0;255;223m[ \033[38;2;100;0;66mMAPPED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // ciemny fiolet
            static constexpr const char* WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // rozowy
            static constexpr const char* BEGUN = "\033[38;2;0;255;223m[ \033[38;2;255;255;255mBEGUN\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // bialy
            static constexpr const char* ENDED = "\033[38;2;0;255;223m[ \033[38;2;154;154;154mENDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // jasny szary
            static constexpr const char* RESETED = "\033[38;2;0;255;223m[ \033[38;2;0;104;111mRESETED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";     // ala morska zielen                            
            static constexpr const char* SUBMITED = "\033[38;2;0;255;223m[ \033[38;2;125;0;0mSUBMITED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";                         // ala kurwa ciemny czerwony
            static constexpr const char* PRESENTED = "\033[38;2;0;255;223m[ \033[38;2;129;203;0mPRESENTED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: "; // ala kurwa jasny zielony nie wiem kurwa jebac to w pizdu do kurwy zajebanej sobie zmiencie jak wam sie chuje zajebane nie podoba
            static constexpr const char* DESTROYED = "\033[38;2;0;255;223m[ \033[38;2;255;0;0mDESTROYED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";   //czerwony

        }; */

        /*
        struct tecma_engine_messenger_status_types {
            // sekcja vulkana

            static constexpr const char* _VK_QUEUE = "[ VkQueue\t\t\t\t\t]";                 
            static constexpr const char* _VK_EVENT = "[ VkEvent\t\t\t\t\t]";                 
            static constexpr const char* _VK_FENCE = "[ VkFence\t\t\t\t\t]";                 
            static constexpr const char* _VK_IMAGE = "[ VkImage\t\t\t\t\t]";                                   
            static constexpr const char* _VK_DEVICE = "[ VkDevice\t\t\t\t]";                
            static constexpr const char* _VK_BUFFER = "[ VkBuffer\t\t\t\t]";                
            static constexpr const char* _VK_SAMPLER = "[ VkSampler\t\t\t\t]";               
            static constexpr const char* _VK_INSTANCE = "[ VkInstance\t\t\t\t]";              
            static constexpr const char* _VK_PIPELINE = "[ VkPipeline\t\t\t\t]";              
            static constexpr const char* _VK_IMAGE_VIEW = "[ VkImageView\t\t\t\t]";             
            static constexpr const char* _VK_SEMAPHORE = "[ VkSemaphore\t\t\t\t]";             
            static constexpr const char* _VK_QUERY_POOL = "[ VkQueryPool\t\t\t\t]";             
            static constexpr const char* _VK_RENDER_PASS = "[ VkRenderPass\t\t\t]";            
            static constexpr const char* _VK_BUFFER_VIEW = "[ VkBufferView\t\t\t]";            
            static constexpr const char* _VK_SURFACE_KHR = "[ VkSurfaceKHR\t\t\t]";            
            static constexpr const char* _VK_COMMAND_POOL = "[ VkCommandPool\t\t\t]";           
            static constexpr const char* _VK_FRAME_BUFFER = "[ VkFramebuffer\t\t\t]";           
            static constexpr const char* _VK_SWAPCHAIN_KHR = "[ VkSwapchainKHR\t\t\t]";          
            static constexpr const char* _VK_SHADER_MODULE = "[ VkShaderModule\t\t\t]";          
            static constexpr const char* _VK_DEVICE_MEMORY = "[ VkDeviceMemory\t\t\t]";          
            static constexpr const char* _VK_DESCRIPTOR_SET = "[ VkDescriptorSet\t\t\t]";         
            static constexpr const char* _VK_COMMAND_BUFFER = "[ VkCommandBuffer\t\t\t]";         
            static constexpr const char* _VK_PIPELINE_CACHE = "[ VkPipelineCache\t\t\t]";         
            static constexpr const char* _VK_DESCRIPTOR_POOL = "[ VkDescripotPool\t\t\t]";         
            static constexpr const char* _VK_PHYSICAL_DEVICE = "[ VkPhysicalDevice\t\t]";        
            static constexpr const char* _VK_PIPELINE_LAYOUT = "[ VkPipelineLayout\t\t]";        
            static constexpr const char* _VK_DESCRIPTOR_SET_LAYOUT = "[ VkDescriptorSetLayout\t]";   

        };

        */

        void vulkan_component_status(void *vk_pointer, VkResult result, VkObjectType type, VkFunctionMode mode);
        inline const std::string recognize_vk_result(VkResult result);
        inline const std::string recognize_vk_object_type(VkObjectType type);
        inline const std::string recognize_vk_function_mode(VkFunctionMode mode);
        const std::string allign_vulkan_message(const std::string component);
        const std::string get_final_vk_status_message(const std::string vk_function_mode, const std::string vk_object_type, const std::string vk_result, void *vk_pointer);
        void load_vulkan_dependencies(const VkDevice &_device);

        // sekcja tecmy

        void tecma_component_status(tecma_result result, tecma_object_type type);
        inline const std::string recognize_tecma_result(tecma_result result);
        inline const std::string recognize_tecma_object_type(tecma_object_type type);
        const std::string get_final_tecma_status_message(const std::string _tecma_object_type, const std::string _tecma_result);

    };

};

#endif