#include "tecma_device.hpp"

namespace __TECMA__ {
    __DEVICE__::__DEVICE__(
        GLFWwindow* __window__
    )    {
    
        if(
            __validation_layers_present__ &&
            __are_validation_layers_supported__() &&
            __are_instance_extensions_supported__()
        )   {
            __create_instance__(
                __validation_layers__.data(), 
                static_cast<uint32_t>(__validation_layers__.size())
            );
            __pick_device__();
            if(__are_device_extensions_supported__())   {
                __get_queue_family_indices__();
                __create_surface__(__window__);
                __create_device__(
                    __validation_layers__.data(), 
                    static_cast<uint32_t>(__validation_layers__.size())
                );
                __create_command_pool__();

            }
            else
                __error_messenger__(__ERROR_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__);

        }
        else if(
            !__validation_layers_present__ &&
            __are_instance_extensions_supported__()
        )   {
            __create_instance__(
                nullptr, 
                0
            );
            __pick_device__();
            if(__are_device_extensions_supported__())   {
                __get_queue_family_indices__();
                __create_surface__(__window__);
                __create_device__(    
                    nullptr, 
                    0
                );
                __create_command_pool__();

            }
            else
                __error_messenger__(__ERROR_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__);

        }
        else
            __error_messenger__(__ERROR_FAILED_CREATION_OF_DEVICE_CLASS__);

        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(__physical_device__, __support__.__surface__, &__support__.__capabilities__);
        __get_best_present_mode_available__();
        __support__.__depth_format__ = __find_depth_format__(__physical_device__);

    }

    __DEVICE__::~__DEVICE__()    {
        
    }

    const VkInstance &__DEVICE__::__get_instance__() const { return __instance__; }
    const VkPhysicalDevice &__DEVICE__::__get_physical_device__() const { return __physical_device__; }
    const VkPhysicalDeviceProperties &__DEVICE__::__get_physical_device_priorities__() const { return __physical_device_properties__; }
    const VkPhysicalDeviceFeatures &__DEVICE__::__get_physical_device_features__() const { return __physical_device_features__; }
    const VkSurfaceKHR &__DEVICE__::__get_surface__() const { return __support__.__surface__; }
    const VkSurfaceCapabilitiesKHR &__DEVICE__::__get_surface_capabilities__() const { return __support__.__capabilities__; }
    const VkDevice &__DEVICE__::__get_device__() const { return __device__; }
    const VkCommandPool &__DEVICE__::__get_command_pool__() const { return __command_pool__; }
    const uint32_t &__DEVICE__::__get_queue_family_index__() const { return __support__.__queue_family_index__; }
    const VkDeviceQueueCreateInfo &__DEVICE__::__get_queue_family_create_info__() const { return __queue_family_info__; }
    const __SWAPCHAIN_SUPPORT__ &__DEVICE__::__get_swapchain_support__() const { return __support__; }

    void __DEVICE__::__create_instance__(
        const char** __layers__, 
        uint32_t __layer_count__
    )   {

        VkApplicationInfo __app_info__{};

        __app_info__.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        __app_info__.pNext = nullptr;
        __app_info__.apiVersion = VK_API_VERSION_1_4;
        __app_info__.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        __app_info__.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        __app_info__.pApplicationName = __APPLICATION_NAME__;
        __app_info__.pEngineName = __ENGINE_NAME__;

        VkInstanceCreateInfo __instance_info__{};

        __instance_info__.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        __instance_info__.pNext = nullptr;
        __instance_info__.flags = 0;
        __instance_info__.pApplicationInfo = &__app_info__;
        __instance_info__.enabledExtensionCount = static_cast<uint32_t>(__instance_extensions__.size());
        __instance_info__.ppEnabledExtensionNames = __instance_extensions__.data();
        __instance_info__.enabledLayerCount = __layer_count__;
        __instance_info__.ppEnabledLayerNames = __layers__;

        __vulkan_status_messenger__(
            vkCreateInstance(&__instance_info__, nullptr, &__instance__),
            VK_OBJECT_TYPE_INSTANCE,
            __instance__,
            __CREATE__
        );

    }

    void __DEVICE__::__pick_device__()  {
        uint32_t __device_count__ = 0;

        __vulkan_status_messenger__(
            vkEnumeratePhysicalDevices(__instance__, &__device_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __ENUMERATE__
        );

        std::vector<VkPhysicalDevice> __devices__(__device_count__);

        __vulkan_status_messenger__(
            vkEnumeratePhysicalDevices(__instance__, &__device_count__, __devices__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __devices__.data(),
            __ENUMERATE__
        );

        __physical_device__ = __devices__[0];

        vkGetPhysicalDeviceFeatures(__physical_device__, &__physical_device_features__);
        vkGetPhysicalDeviceProperties(__physical_device__, &__physical_device_properties__);
        vkGetPhysicalDeviceMemoryProperties(__physical_device__, &__support__.__memory_properties__);

    }

    void __DEVICE__::__create_surface__(GLFWwindow* __window__)   {
        #if defined(__WIN32) || defined(__WIN64)
            VkWin32SurfaceCreateInfo __surface_info__{};
            __surface_info__.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            __surface_info__.pNext = nullptr;
            __surface_info__.flags = 0;
        #elif defined(__linux__)
            VkXlibSurfaceCreateInfoKHR __surface_info__{};

            __surface_info__.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            __surface_info__.pNext = nullptr;
            __surface_info__.flags = 0;
            __surface_info__.dpy = glfwGetX11Display();
            __surface_info__.window = (Window)glfwGetX11Window(__window__);

            __vulkan_status_messenger__(
                vkCreateXlibSurfaceKHR(__instance__, &__surface_info__, nullptr, &__support__.__surface__),
                VK_OBJECT_TYPE_SURFACE_KHR,
                __support__.__surface__,
                __CREATE__
            );

        #endif

    }

    void __DEVICE__::__get_queue_family_indices__() {
        uint32_t __queue_family_count__ = 0;

        vkGetPhysicalDeviceQueueFamilyProperties(
            __physical_device__,
            &__queue_family_count__,
            nullptr
        );

        if(__queue_family_count__ == 0)
            __error_messenger__(__ERROR_QUEUE_FAMILY_COUNT_IS_ZERO__);

        std::vector<VkQueueFamilyProperties> properties(__queue_family_count__);

        vkGetPhysicalDeviceQueueFamilyProperties(
            __physical_device__,
            &__queue_family_count__,
            properties.data()
        );

        uint32_t index = 0;

        for(auto& property : properties)    {
            if(
                property.queueFlags & VK_QUEUE_GRAPHICS_BIT &&
                property.queueFlags & VK_QUEUE_COMPUTE_BIT &&
                property.queueFlags & VK_QUEUE_TRANSFER_BIT 
            ) { 
                priorities.resize(property.queueCount);

                for(int i = 0; i < property.queueCount; i++)
                    priorities[i] = 1;

                    __support__.__queue_family_index__ = index;
                __queue_family_info__ = VkDeviceQueueCreateInfo{
                    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .queueFamilyIndex = index,
                    .queueCount = property.queueCount,
                    .pQueuePriorities = priorities.data()
                }; 

                break;

            }
            
            index++;

        }

        if(__support__.__queue_family_index__ == -1)
            __error_messenger__(__ERROR_THERE_IS_NO_QUEUE_FAMILY_CREATE_INFO__);

    }

    void __DEVICE__::__create_device__(
        const char** __layers__, 
        uint32_t __layer_count__
    
    )    {
        VkDeviceCreateInfo __device_info__{};

        __device_info__.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        __device_info__.pNext = nullptr;
        __device_info__.flags = 0;
        __device_info__.enabledExtensionCount = static_cast<uint32_t>(__device_extensions__.size());
        __device_info__.ppEnabledExtensionNames = __device_extensions__.data();
        __device_info__.enabledLayerCount = __layer_count__;
        __device_info__.ppEnabledLayerNames = __layers__;
        __device_info__.pEnabledFeatures = &__physical_device_features__;
        __device_info__.queueCreateInfoCount = 1;
        __device_info__.pQueueCreateInfos = &__queue_family_info__;

        __vulkan_status_messenger__(
            vkCreateDevice(__physical_device__, &__device_info__, nullptr, &__device__),
            VK_OBJECT_TYPE_DEVICE,
            __device__,
            __CREATE__
        );

    }
    
    void __DEVICE__::__create_command_pool__()  {
        VkCommandPoolCreateInfo __pool_info__{};
        
        __pool_info__.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        __pool_info__.pNext = nullptr;
        __pool_info__.flags = 0;
        __pool_info__.queueFamilyIndex = __support__.__queue_family_index__;

        __vulkan_status_messenger__ (
            vkCreateCommandPool(__device__, &__pool_info__, nullptr, &__command_pool__),
            VK_OBJECT_TYPE_COMMAND_POOL,
            __command_pool__,
            __CREATE__
        );

    }

    bool __DEVICE__::__are_validation_layers_supported__()  {
        uint32_t __layer_count__ = 0;

        __vulkan_status_messenger__(
            vkEnumerateInstanceLayerProperties(&__layer_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __ENUMERATE__
        );

        std::vector<VkLayerProperties> __layers__(__layer_count__);

        __vulkan_status_messenger__(
            vkEnumerateInstanceLayerProperties(&__layer_count__, __layers__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __layers__.data(),
            __ENUMERATE__
        );

        int supported = 0;

        for(auto& layer : __layers__)   {
            for(int i = 0; i < __validation_layers__.size(); i++)   {
                if(strcmp(layer.layerName, __validation_layers__[i]) == 0)
                    supported++;

            }

        }

        if(supported != __validation_layers__.size())
            __error_messenger__(__ERROR_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__);

        return true;

    }

    bool __DEVICE__::__are_instance_extensions_supported__()    {
        uint32_t __extension_count__ = 0;

        __vulkan_status_messenger__(
            vkEnumerateInstanceExtensionProperties(nullptr, &__extension_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __ENUMERATE__
        );

        std::vector<VkExtensionProperties> __extensions__(__extension_count__);

        __vulkan_status_messenger__(
            vkEnumerateInstanceExtensionProperties(nullptr, &__extension_count__, __extensions__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __extensions__.data(),
            __ENUMERATE__
        );

        int supported = 0;

        for(auto& extension : __extensions__)   {
            for(int i = 0; i < __instance_extensions__.size(); i++)   {
                if(strcmp(extension.extensionName, __instance_extensions__[i]) == 0)
                    supported++;

            }

        }

        if(supported != __instance_extensions__.size())
            __error_messenger__(__ERROR_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__);

        return true;

    }

    bool __DEVICE__::__are_device_extensions_supported__()  {
        uint32_t __extension_count__ = 0;

        __vulkan_status_messenger__(
            vkEnumerateDeviceExtensionProperties(__physical_device__, nullptr, &__extension_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __ENUMERATE__
        );

        std::vector<VkExtensionProperties> __extensions__(__extension_count__);

        __vulkan_status_messenger__(
            vkEnumerateDeviceExtensionProperties(__physical_device__, nullptr, &__extension_count__, __extensions__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __extensions__.data(),
            __ENUMERATE__
        );

        int supported = 0;

        for(auto& extension : __extensions__)   {
            for(int i = 0; i < __device_extensions__.size(); i++)   {
                if(strcmp(extension.extensionName, __device_extensions__[i]) == 0)
                    supported++;

            }

        }

        if(supported != __device_extensions__.size())
            __error_messenger__(__ERROR_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__);

        return true;

    }

    void __DEVICE__::__get_best_present_mode_available__()  {
        uint32_t __present_modes_count__ = 0;

        __vulkan_status_messenger__(
            vkGetPhysicalDeviceSurfacePresentModesKHR(__physical_device__, __support__.__surface__, &__present_modes_count__, nullptr),
            VK_OBJECT_TYPE_UNKNOWN,
            nullptr,
            __GET__
        );

        std::vector<VkPresentModeKHR> __present_modes__(__present_modes_count__);

        __vulkan_status_messenger__(
            vkGetPhysicalDeviceSurfacePresentModesKHR(__physical_device__, __support__.__surface__, &__present_modes_count__, __present_modes__.data()),
            VK_OBJECT_TYPE_UNKNOWN,
            __present_modes__.data(),
            __GET__
        );

        std::vector<VkPresentModeKHR> __ranked_present_modes__ =     {
            VK_PRESENT_MODE_MAILBOX_KHR,
            VK_PRESENT_MODE_IMMEDIATE_KHR,
            VK_PRESENT_MODE_FIFO_RELAXED_KHR,
            VK_PRESENT_MODE_FIFO_KHR
        };

        for(int i = 0; i < __ranked_present_modes__.size(); i++) 
            for(auto& present_mode : __present_modes__) {
                if(present_mode == __ranked_present_modes__[i]) {
                    __support__.__present_mode__ = present_mode;
                    return;

                }

            }

    }

};

/*

<style>

:root {
  --mymfing-backgroundcolor: rgba(50, 50, 50, 1);
  --mymfing-padding: 3px;
  --mymfing-boxesbackgroundcolor: rgba(200, 200, 200, 1);
  --mymfing-colorname: rgba(200, 200, 200, 1);
  --mymfing-margin: 5px;
  --mymfing-border: 5px solid rgba(0, 0, 0, 1);
}

.body {
     border: none;
box-shadow: none;
}

.col.w-40.left {
    background-color: var(--mymfing-backgroundcolor);
}

.col.right {
background: var(--mymfing-backgroundcolor);
}

span {
color: var(--mymfing-boxesbackgroundcolor);
text-align: center;
}

.mood {
text-align: center;
border: var(--mymfing-border);
border-radius: var(--mymfing-padding);
background-color: var(--mymfing-boxesbackgroundcolor);
margin-top: var(--mymfing-margin);
margin-bottom: var(--mymfing-margin);

}

.general-about {
text-align: center;
border: var(--mymfing-border);
border-radius: var(--mymfing-padding);
background-color: var(--mymfing-boxesbackgroundcolor);
padding: var(--mymfing-padding);
}

.profile .url-info {
text-align: center;
border: var(--mymfing-border);
border-radius: var(--mymfing-padding);
background-color: var(--mymfing-boxesbackgroundcolor); 
}

.profile .contact {
text-align: center;
border: var(--mymfing-border);
border-radius: var(--mymfing-padding);
background-color: var(--mymfing-boxesbackgroundcolor);

}

</style>

*/