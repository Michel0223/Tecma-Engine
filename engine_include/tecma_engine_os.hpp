#ifndef TECMA_ENGINE_OS_HPP
#define TECMA_ENGINE_OS_HPP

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

namespace tecma_engine  {
    typedef enum TECMA_OS   {
        TECMA_OS_WINDOW = 0,
        TECMA_OS_LINUX = 1,
    };

};

#endif