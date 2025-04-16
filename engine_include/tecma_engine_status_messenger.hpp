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
    #include <vulkan/vulkan.h>
    #include <X11/Xlib.h>
    #include <vulkan/vulkan_xlib.h>

    #include <GLFW/glfw3.h>

    #define GLFW_INCLUDE_VULKAN

    #define GLFW_EXPOSE_NATIVE_XLIB

    #include <GLFW/glfw3native.h>
#endif

#include <string>
#include <iostream>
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

        extern PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR;
        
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

        void vulkan_component_status(void *vk_pointer, VkResult result, VkObjectType type, VkFunctionMode mode);
        inline const std::string recognize_vk_result(VkResult result);
        inline const std::string recognize_vk_object_type(VkObjectType type);
        inline const std::string recognize_vk_function_mode(VkFunctionMode mode);
        const std::string allign_vulkan_message(const std::string component);
        const std::string get_final_vk_status_message(const std::string vk_function_mode, const std::string vk_object_type, const std::string vk_result, void *vk_pointer);
        void load_vulkan_dependencies(const VkDevice &_device);

 // ALLOCATED   /
 // CREATED     / 
 // BINDED      /
 // BEGUN       /
 // EMDED       /     
 // MAPPED      /
 // WAITED      /
 // RESETED     /
 // SUBMITED    /
 // PRESENTED   /

        // sekcja tecmy

        void tecma_component_status(tecma_result result, tecma_object_type type);
        inline const std::string recognize_tecma_result(tecma_result result);
        inline const std::string recognize_tecma_object_type(tecma_object_type type);
        const std::string get_final_tecma_status_message(const std::string _tecma_object_type, const std::string _tecma_result);

    };

};

#endif