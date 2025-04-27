#include "tecma_engine_core.hpp"

///////////////////////////////////////
// check list                        //
//                                   //
// tworzenie okna - check            //
// tworzenie VkInstance - check      //
// tworzenie VkSurfaceKHR - check    //
// wybranie VkPhysicalDevice - check //
// tworzenie VkDevice - check        //
// tworzenie VkCommandPool - check   //
///////////////////////////////////////

namespace __TECMA_ENGINE__  {
    __TECMA_ENGINE_CORE__:: __TECMA_ENGINE_CORE__() {
        // jak będzie VkDevice gotowe \/

        // vkCmdPushDescriptorSetKHR = 
        // (PFN_vkCmdPushDescriptorSetKHR)vkGetDeviceProcAddr(_device, "vkCmdPushDescriptorSetKHR");

        __application_info__.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        __application_info__.pNext = nullptr;
        __application_info__.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        __application_info__.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        __application_info__.apiVersion = VK_API_VERSION_1_4;
        __application_info__.pApplicationName = __APPLICATION_NAME__;
        __application_info__.pEngineName = __ENGINE_NAME__;

    }

    void __TECMA_ENGINE_CORE__::__init_core__(
        __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, 
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, 
        __TECMA_VK_RENDERER_CREATION_COMPONENTS__ &_renderer_components
    ) {    
        __create_window__(_window_components);
        __create_instance__(nullptr, 0);

        #if defined(__WIN32) || defined(__WIN64)
            __create_window_surface__(_window_components, nullptr, 0);
        #elif defined(__linux__)
            __create_window_surface__(_window_components, nullptr, 0);
        #endif

        _swapchain_components.__capabilities__.currentExtent.width = static_cast<uint32_t>(_window_components.__parameters__.__width__);
        _swapchain_components.__capabilities__.currentExtent.height = static_cast<uint32_t>(_window_components.__parameters__.__height__);

        __get_all_physical_devices__(__device_components__);
        __assign_available_physical_device__(__device_components__);
        __get_queues_create_infos__(__device_components__, _window_components);
        __create_device__(__device_components__);
        __device_components__.__command_pool__.resize(__device_components__.__queue_family_indices__.size());

        for(int i = 0; i < __device_components__.__command_pool__.size(); i++)
            __create_command_pool__(__device_components__, __device_components__.__command_pool__[i], __device_components__.__parameters__.__command_pool_p_next__, __device_components__.__parameters__.__command_pool_create_flags__, __device_components__.__queue_family_indices__[i]);

        __create_swapchain__(__device_components__, _window_components, _swapchain_components);
        __create_swapchain_image_views__(__device_components__, _swapchain_components);
        __create_render_pass__(__device_components__, _swapchain_components);
        __create_depth_resources__(__device_components__, _swapchain_components);
        __create_frame_buffers__(__device_components__, _swapchain_components);
        __create_sync_objects__(__device_components__, _swapchain_components);

        for(int i = 0; i < __device_components__.__command_pool__.size(); i++)  {
            if(i == 0)
                __create_command_buffers__(__device_components__, _renderer_components._graphics_pipeline_components.__command_buffers__, __device_components__.__command_pool__[i]);
            else
                __create_command_buffers__(__device_components__, _renderer_components._compute_pipeline_components.__command_buffers__, __device_components__.__command_pool__[i]);

        }
        __create_graphics_pipeline__(__device_components__, _renderer_components._graphics_pipeline_components, _swapchain_components);
        __create_compute_pipeline__(__device_components__, _renderer_components._compute_pipeline_components, _swapchain_components);

    }

    void __TECMA_ENGINE_CORE__::__add_device__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components)   {
        if(__engine_used_devices__ < __engine_available_devices__.size()) {
            vkGetPhysicalDeviceFeatures(__engine_available_devices__[__engine_available_devices__.size()], &__device_components__.__physical_device_features__);
            
            __get_queues_create_infos__(__device_components__, _window_components);

            __create_device__(__device_components__);

        }
        else
            __warning_messenger__(__TECMA_ENGINE_CANT_ADD_MORE_THAN_CURRENT_PHYSICAL_DEVICES_COUNT__);

    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__create_window__(__TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components) {
        if(!glfwInit())
            __error_messenger__(__TECMA_GLFW_FAILED_INIT__, nullptr);

        _window_components.__window__ = glfwCreateWindow(_window_components.__parameters__.__width__, _window_components.__parameters__.__height__, _window_components.__parameters__.__title__, nullptr, nullptr);

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        if(!_window_components.__window__)
            __error_messenger__(__TECMA_GLFW_FAILED_WINDOW_CREATION__, _window_components.__window__);

        __status_messenger__(__TECMA_GLFW_WINDOW_CREATED_WITH_SUCCESS__);

    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__check_for_required_instance_extensions__()    {
        uint32_t _instance_extensions_count = 0;

        __outcome__ = vkEnumerateInstanceExtensionProperties(nullptr, &_instance_extensions_count, nullptr);

        if(_instance_extensions_count == 0 ||  __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_INSTANCE_EXTENSIONS__, nullptr);

        std::vector<VkExtensionProperties> _available_extensions(_instance_extensions_count);

        vkEnumerateInstanceExtensionProperties(nullptr, &_instance_extensions_count, _available_extensions.data());

        int _suported_extensions_count = 0;

        for(auto& extension : _available_extensions)    {
            for(int i = 0; i < __required_instance_extensions__.size(); i++)
                if(strcmp(extension.extensionName, __required_instance_extensions__[i]) == 0)
                    _suported_extensions_count++;

        }

        if(__required_instance_extensions__.size() != _suported_extensions_count)
            __error_messenger__(__TECMA_VK_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__, nullptr);

    }

    // CHECK

    #ifndef NDEBUG
        void __TECMA_ENGINE_CORE__::__check_for_validation_layers__()   {
            uint32_t _layer_count = 0;

            __outcome__ = vkEnumerateInstanceLayerProperties(&_layer_count, nullptr);

            if(_layer_count == 0 || __outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__, nullptr);

            std::vector<VkLayerProperties> _available_layers(_layer_count);

            __outcome__ = vkEnumerateInstanceLayerProperties(&_layer_count, _available_layers.data());

            int _supported_layer_count = 0;

            for(int i = 0; i < _available_layers.size(); i++)   {
                for(int j = 0; j < __validation_layers__.size(); j++)
                    if(strcmp(_available_layers[i].layerName, __validation_layers__[j]) == 0)
                        _supported_layer_count++;

            }

            if(_supported_layer_count != __validation_layers__.size() || __outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_VALIDATION_LAYERS_NOT_SUPPORTED__, nullptr);

        }
    #endif

    // CHECK

    void __TECMA_ENGINE_CORE__::__create_instance__(void* _p_next, VkInstanceCreateFlags _flags)  {
        VkInstanceCreateInfo _instance_info{};

        _instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        _instance_info.pNext = _p_next;
        _instance_info.flags = _flags;
        _instance_info.pApplicationInfo = &__application_info__;

        __check_for_required_instance_extensions__();

        _instance_info.ppEnabledExtensionNames = __required_instance_extensions__.data();
        _instance_info.enabledExtensionCount = static_cast<uint32_t>(__required_instance_extensions__.size());

        #ifdef NDEBUG
            _instance_info.ppEnabledLayerNames = nullptr;
            _instance_info.enabledLayerCount = 0;
        #else
            __check_for_validation_layers__();

            _instance_info.ppEnabledLayerNames = __validation_layers__.data();
            _instance_info.enabledLayerCount = static_cast<uint32_t>(__validation_layers__.size());
        #endif

        __outcome__ = vkCreateInstance(&_instance_info, nullptr, &__instance__);

        if(__outcome__ != VK_SUCCESS)   
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_INSTANCE__, __instance__);

        __status_messenger__(__TECMA_VK_INSTANCE_CREATED_WITH_SUCCESS__);

    }

    // CHECK

    
        #if defined(__WIN32) || (__WIN64)
        void __TECMA_ENGINE_CORE__::__create_window_surface__(__TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, void* _p_next, VkWin32SurfaceCreateFlags _flags) {
            VkWin32SurfaceCreateInfoKHR win32_surface_info{};

            win32_surface_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
            win32_surface_info.pNext = _p_next;
            win32_surface_info.flags = _flags;
            win32_surface_info.hwnd = glfwGetWin32Window(_window);
            win32_surface_info.hinstance = GetModuleHandle(nullptr);

            __outcome__ = vkCreateWin32SurfaceKHR(__instance__, &win32_surface_info, nullptr, &_surface);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SURFACE__, _surface);

            __status_messenger__(__TECMA_VK_WIN32_SURFACE_CREATED_WITH_SUCCESS__);

        }
        #elif defined(__linux__)
        void __TECMA_ENGINE_CORE__::__create_window_surface__(__TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, void* _p_next, VkXlibSurfaceCreateFlagsKHR _flags) {
            VkXlibSurfaceCreateInfoKHR xlib_surface_info{};

            xlib_surface_info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            xlib_surface_info.pNext = _p_next;
            xlib_surface_info.flags = _flags;
            xlib_surface_info.dpy = XOpenDisplay(nullptr);
            xlib_surface_info.window = (Window)glfwGetX11Window(_window_components.__window__);

            __outcome__ = vkCreateXlibSurfaceKHR(__instance__, &xlib_surface_info, nullptr, &_window_components.__surface__);

            if(__outcome__!= VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SURFACE__, _window_components.__surface__);
            
            __status_messenger__(__TECMA_VK_XLIB_SURFACE_CREATED_WITH_SUCCESS__);

        }
        #endif

    // CHECK

    void __TECMA_ENGINE_CORE__::__get_all_physical_devices__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__)    {
        uint32_t _device_count = 0;

        __outcome__ = vkEnumeratePhysicalDevices(__instance__, &_device_count, nullptr);

        if(_device_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__, __device_components__.__physical_device__);

        __engine_available_devices__.resize(_device_count);

        __outcome__ = vkEnumeratePhysicalDevices(__instance__, &_device_count, __engine_available_devices__.data());

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__, __device_components__.__physical_device__);

    }

    void __TECMA_ENGINE_CORE__::__assign_available_physical_device__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__)   {
        if(__engine_used_devices__ < __engine_available_devices__.size())    {
            __device_components__.__physical_device__ = __engine_available_devices__[__engine_used_devices__];
            __engine_used_devices__++;

        }
        else
            __warning_messenger__(__TECMA_ENGINE_CANT_ADD_MORE_THAN_CURRENT_PHYSICAL_DEVICES_COUNT__);

    }

    void __TECMA_ENGINE_CORE__::__check_for_device_required_extensions__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__)    {
        uint32_t _device_extensions_count = 0;

        __outcome__ = vkEnumerateDeviceExtensionProperties(__device_components__.__physical_device__, nullptr, &_device_extensions_count, nullptr);

        if(_device_extensions_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_DEVICE_EXTENSIONS_PRESENT__, nullptr);

        std::vector<VkExtensionProperties> _available_extensions(_device_extensions_count);

        __outcome__ = vkEnumerateDeviceExtensionProperties(__device_components__.__physical_device__, nullptr, &_device_extensions_count, _available_extensions.data());

        int _supported_extensions_count = 0;

        for(auto& extension : _available_extensions)    {
           for(int i = 0; i < __required_device_extensions__.size(); i++)    
                if(strcmp(extension.extensionName, __required_device_extensions__[i]) == 0)
                    _supported_extensions_count++;

        }

        if(__required_device_extensions__.size() != _supported_extensions_count || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__, nullptr);

    }

    // tu bedzie mordor

    void __TECMA_ENGINE_CORE__::__get_queues_create_infos__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &__window_components__)  {
        uint32_t _queue_family_properties_count = 0;

        vkGetPhysicalDeviceQueueFamilyProperties(__device_components__.__physical_device__, &_queue_family_properties_count, nullptr);

        if(_queue_family_properties_count == 0)
            __error_messenger__(__TECMA_VK_NO_QUEUE_FAMILY_PROPERTIES__, nullptr);

        std::vector<VkQueueFamilyProperties> _queue_family_properties(_queue_family_properties_count);

        vkGetPhysicalDeviceQueueFamilyProperties(__device_components__.__physical_device__, &_queue_family_properties_count, _queue_family_properties.data());

        uint32_t index = 0;

        for(auto& queue_family_property : _queue_family_properties) {
            VkBool32 supported = VK_FALSE;

            __outcome__ = vkGetPhysicalDeviceSurfaceSupportKHR(__device_components__.__physical_device__, index, __window_components__.__surface__, &supported);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_TO_GET_SURFACE_SUPPORT__, nullptr);

            if((queue_family_property.queueFlags & VK_QUEUE_GRAPHICS_BIT) && 
               (__device_components__.__parameters__.__purpose__ & __TECMA_ENGINE_DEVICE_PURPOSE_GRAPHICS__) && 
               (supported == VK_TRUE))   {
                const float _queue_priority = 1.0f;
                __device_components__.__device_queue_create_infos__.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = index,
                        .queueCount = 1,
                        .pQueuePriorities = &_queue_priority,
                    }
                );

                __device_components__.__graphics_queue_index__ = index;
                __device_components__.__queue_family_indices__.push_back(index);
            
            }
            else if((queue_family_property.queueFlags & VK_QUEUE_COMPUTE_BIT) && 
                    (__device_components__.__parameters__.__purpose__ & __TECMA_ENGINE_DEVICE_PURPOSE_COMPUTE__) && 
                    (supported == VK_TRUE))   {
                const float _queue_priority = 1.0f;
                __device_components__.__device_queue_create_infos__.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = index,
                        .queueCount = 1,
                        .pQueuePriorities = &_queue_priority,
                    }
                );

                __device_components__.__compute_queue_index__ = index;
                __device_components__.__queue_family_indices__.push_back(index);

            }
            else if((queue_family_property.queueFlags & VK_QUEUE_TRANSFER_BIT) && 
                    (__device_components__.__parameters__.__purpose__ & __TECMA_ENGINE_DEVICE_PURPOSE_TRANSFER__) && 
                    (supported == VK_TRUE))   {
                const float _queue_priority = 1.0f;        
                __device_components__.__device_queue_create_infos__.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = index,
                        .queueCount = 1,
                        .pQueuePriorities = &_queue_priority,
                    }
                );

                __device_components__.__transfer_queue_index__ = index;
                __device_components__.__queue_family_indices__.push_back(index);

            }

            index++;

        }

        if(__device_components__.__device_queue_create_infos__.size() == 0)
            __error_messenger__(__TECMA_VK_FAILED_TO_GET_QUEUES_CREATE_INFOS__, nullptr);

    }

    void __TECMA_ENGINE_CORE__::__create_device__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__)    {
        VkDeviceCreateInfo _device_info{};

        _device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        _device_info.pNext = __device_components__.__parameters__.__p_next__;
        _device_info.flags = __device_components__.__parameters__.__create_flags__;

        #ifdef NDEBUG
            _device_info.ppEnabledLayerNames = nullptr;
            _device_info.enabledLayerCount = 0
        #else
            _device_info.ppEnabledLayerNames = __validation_layers__.data();
            _device_info.enabledLayerCount = static_cast<uint32_t>(__validation_layers__.size());
        #endif
        
        __check_for_device_required_extensions__(__device_components__);

        _device_info.ppEnabledExtensionNames = __required_device_extensions__.data();
        _device_info.enabledExtensionCount = static_cast<uint32_t>(__required_device_extensions__.size());

        vkGetPhysicalDeviceFeatures(__device_components__.__physical_device__, &__device_components__.__physical_device_features__);

        _device_info.pEnabledFeatures = &__device_components__.__physical_device_features__;

        _device_info.pQueueCreateInfos = __device_components__.__device_queue_create_infos__.data();
        _device_info.queueCreateInfoCount = static_cast<uint32_t>(__device_components__.__device_queue_create_infos__.size());

        __outcome__ = vkCreateDevice( __device_components__.__physical_device__, &_device_info, nullptr,  &__device_components__.__device__);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_DEVICE__, __device_components__.__device__);

        __status_messenger__(__TECMA_VK_DEVICE_CREATED_WITH_SUCCESS__);

        if(__device_components__.__graphics_queue_index__ != -1) {
            vkGetDeviceQueue(__device_components__.__device__, __device_components__.__graphics_queue_index__, 0, &__device_components__.__graphics_queue__);
            __status_messenger__(__TECMA_VK_QUEUE_GRAPHICS_GOT_WITH_SUCCESS__);
        }
        if(__device_components__.__compute_queue_index__ != -1)    {
            vkGetDeviceQueue(__device_components__.__device__, __device_components__.__compute_queue_index__, 0, &__device_components__.__compute_queue__);
            __status_messenger__(__TECMA_VK_QUEUE_COMPUTE_GOT_WITH_SUCCESS__);
        }
        if(__device_components__.__transfer_queue_index__ != -1)   {
            vkGetDeviceQueue(__device_components__.__device__, __device_components__.__transfer_queue_index__, 0, &__device_components__.__transfer_queue__);
            __status_messenger__(__TECMA_VK_QUEUE_TRANSFER_GOT_WITH_SUCCESS__);
        }

    }

    void __TECMA_ENGINE_CORE__::__create_command_pool__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, VkCommandPool &_comand_pool, void* _p_next, VkCommandPoolCreateFlags &_flags, uint32_t &_queue_family_index)    {
        VkCommandPoolCreateInfo _command_pool_info{};

        _command_pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        _command_pool_info.pNext = _p_next;
        _command_pool_info.flags = _flags;
        _command_pool_info.queueFamilyIndex = _queue_family_index;

        __outcome__ = vkCreateCommandPool(__device_components__.__device__, &_command_pool_info, nullptr, &_comand_pool);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_COMMAND_POOL__, &_comand_pool);

        __status_messenger__(__TECMA_VK_COMMAND_POOL_CREATED_WITH_SUCCESS__);

    }

    void __TECMA_ENGINE_CORE__::__get_surface_format__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components) {
        uint32_t _surface_formats_count = 0;

        __outcome__ = vkGetPhysicalDeviceSurfaceFormatsKHR(__device_components__.__physical_device__, _window_components.__surface__, &_surface_formats_count, nullptr);

        if(_surface_formats_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SURFACE_FORMAT_PRESENT__, nullptr);

        std::vector<VkSurfaceFormatKHR> _surface_formats(_surface_formats_count);

        __outcome__ = vkGetPhysicalDeviceSurfaceFormatsKHR(__device_components__.__physical_device__, _window_components.__surface__, &_surface_formats_count, _surface_formats.data());

        if(_surface_formats.size() == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SURFACE_FORMAT_PRESENT__, nullptr);

        if(VK_FORMAT_B8G8R8A8_UNORM == _swapchain_components.__parameters__.__requested_surface_format__.format && VK_COLOR_SPACE_SRGB_NONLINEAR_KHR == _swapchain_components.__parameters__.__requested_surface_format__.colorSpace)
            return;

        for(auto& surface_format : _surface_formats)    {
            if(surface_format.format == _swapchain_components.__parameters__.__requested_surface_format__.format && surface_format.colorSpace == _swapchain_components.__parameters__.__requested_surface_format__.colorSpace)                  
                return;

        }

        __warning_messenger__(__TECMA_VK_REQUESTED_SURFACE_FORMAT_NOT_SUPPORTED__);

        _swapchain_components.__parameters__.__requested_surface_format__ = VkSurfaceFormatKHR{.format = VK_FORMAT_B8G8R8A8_UNORM, .colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};

    }

    void __TECMA_ENGINE_CORE__::__get_present_mode__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components) {
        uint32_t _present_mode_count = 0;
        
        __outcome__ = vkGetPhysicalDeviceSurfacePresentModesKHR(__device_components__.__physical_device__, _window_components.__surface__, &_present_mode_count, nullptr);
        
        if(_present_mode_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PRESENT_MODE_PRESENT__, nullptr);

        std::vector<VkPresentModeKHR> _present_modes(_present_mode_count);

        __outcome__ = vkGetPhysicalDeviceSurfacePresentModesKHR(__device_components__.__physical_device__, _window_components.__surface__, &_present_mode_count, _present_modes.data());

        if(_present_modes.size() == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PRESENT_MODE_PRESENT__, nullptr);

        for(auto& present_mode : _present_modes)    {
            if(present_mode == _swapchain_components.__parameters__.__requested_present_mode__)
                return;

        }

        __warning_messenger__(__TECMA_VK_REQUESTED_PRESENT_MODE_NOT_SUPPORTED__);

        _swapchain_components.__parameters__.__requested_present_mode__ = VK_PRESENT_MODE_FIFO_KHR;

    }

    void __TECMA_ENGINE_CORE__::__get_composite_alpha__(__TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components)  {
        if(_swapchain_components.__parameters__.__requested_composite_alpha__ & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) { _swapchain_components.__composite_alpha__ = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR; }
        else if(_swapchain_components.__parameters__.__requested_composite_alpha__ & VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR) { _swapchain_components.__composite_alpha__ = VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR; }
        else if(_swapchain_components.__parameters__.__requested_composite_alpha__ & VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR) { _swapchain_components.__composite_alpha__ = VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR; }
        else if(_swapchain_components.__parameters__.__requested_composite_alpha__ & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) { _swapchain_components.__composite_alpha__ = VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR; }
        else    { __error_messenger__(__TECMA_VK_COMPOSITE_ALPHA_NOT_RECOGNIZED__, nullptr); }

    }

    void __TECMA_ENGINE_CORE__::__create_swapchain_support__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_components, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components)   {
        __outcome__ = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(__device_components__.__physical_device__, _window_components.__surface__, &_swapchain_components.__capabilities__);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_TO_GET_PHYSICAL_DEVICE_CAPABILITES__, &_swapchain_components.__capabilities__);

        __get_composite_alpha__(_swapchain_components);
        _swapchain_components.__tranform__ = _swapchain_components.__capabilities__.currentTransform;
        _swapchain_components.__min_image_count__ = _swapchain_components.__capabilities__.minImageCount + 1;
        _swapchain_components.__swapchain_extent__ = _swapchain_components.__capabilities__.currentExtent;

    }

    void __TECMA_ENGINE_CORE__::__create_swapchain__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &_window_components, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)   {
        __create_swapchain_support__(__device_components__, _swapchain_support, _window_components);
        VkSwapchainCreateInfoKHR _swapchain_info{};

        _swapchain_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        _swapchain_info.pNext = _swapchain_support.__parameters__.__p_next__;
        _swapchain_info.flags = _swapchain_support.__parameters__.__flags__;
        _swapchain_info.surface = _window_components.__surface__;
        _swapchain_info.imageFormat = _swapchain_support.__parameters__.__requested_surface_format__.format;
        _swapchain_info.imageColorSpace = _swapchain_support.__parameters__.__requested_surface_format__.colorSpace;
        _swapchain_info.imageArrayLayers = _swapchain_support.__image_array_layers__;
        _swapchain_info.minImageCount = _swapchain_support.__min_image_count__;
        _swapchain_info.presentMode = _swapchain_support.__parameters__.__requested_present_mode__;
        
        if(__device_components__.__queue_family_indices__.size() > 1)    {
            _swapchain_support.__sharing_mode__ = VK_SHARING_MODE_CONCURRENT;
            _swapchain_info.imageSharingMode = _swapchain_support.__sharing_mode__;
            _swapchain_info.pQueueFamilyIndices = __device_components__.__queue_family_indices__.data();
            _swapchain_info.queueFamilyIndexCount = static_cast<uint32_t>(__device_components__.__queue_family_indices__.size());
        
        }
        else {
            _swapchain_support.__sharing_mode__ = VK_SHARING_MODE_EXCLUSIVE;
            _swapchain_info.pQueueFamilyIndices = nullptr;
            _swapchain_info.queueFamilyIndexCount = 0;
        
        }

        _swapchain_info.imageUsage = _swapchain_support.__image_usage_flags__;
        _swapchain_info.preTransform = _swapchain_support.__tranform__;
        _swapchain_info.clipped = _swapchain_support.__parameters__.__is_clipped__;
        _swapchain_info.compositeAlpha = _swapchain_support.__composite_alpha__;
        _swapchain_info.imageExtent = _swapchain_support.__swapchain_extent__;

        if(_swapchain_support.__current_swapchain__ == VK_NULL_HANDLE)    {
            __outcome__ = vkCreateSwapchainKHR(__device_components__.__device__, &_swapchain_info, nullptr, &_swapchain_support.__current_swapchain__);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SWAPCHAIN__, _swapchain_support.__current_swapchain__);

        }
        else    {
            VkSwapchainKHR _new_swapchain = VK_NULL_HANDLE;

            __outcome__ = vkCreateSwapchainKHR(__device_components__.__device__, &_swapchain_info, nullptr, &_new_swapchain);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_RECREATION_OF_SWAPCHAIN__, _new_swapchain);

            vkDeviceWaitIdle(__device_components__.__device__);

            vkDestroySwapchainKHR(__device_components__.__device__, _swapchain_support.__current_swapchain__, nullptr);
            
            if(_swapchain_support.__current_swapchain__ != VK_NULL_HANDLE)
                __error_messenger__(__TECMA_VK_FAILED_DESTRUCTION_OF_SWAPCHAIN__, _swapchain_support.__current_swapchain__);

            _swapchain_support.__current_swapchain__ = _new_swapchain;

        }

        __status_messenger__(__TECMA_VK_SWAPCHAIN_CREATED_WITH_SUCCESS__);

    }

    void __TECMA_ENGINE_CORE__::__create_swapchain_image_views__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)  {
        uint32_t _swapchain_image_count = 0;

        __outcome__ = vkGetSwapchainImagesKHR(__device_components__.__device__, _swapchain_support.__current_swapchain__, &_swapchain_image_count, nullptr);

        if(_swapchain_image_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SWAPCHAIN_IMAGES_PRESENT__, nullptr);

            _swapchain_support.__swapchain_images__.resize(_swapchain_image_count);

        __outcome__ = vkGetSwapchainImagesKHR(__device_components__.__device__, _swapchain_support.__current_swapchain__, &_swapchain_image_count, _swapchain_support.__swapchain_images__.data());

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_TO_GET_SWAPCHAIN_IMAGES__, _swapchain_support.__swapchain_images__.data());
    
        _swapchain_support.__swapchain_images_views__.resize(_swapchain_image_count);

        VkImageViewCreateInfo _image_view_info{};

        _image_view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        _image_view_info.pNext = nullptr;
        _image_view_info.flags = 0;
        _image_view_info.format = _swapchain_support.__parameters__.__requested_surface_format__.format;
        _image_view_info.components = _swapchain_support.__swapchain_image_views_component_mapping__;
        _image_view_info.subresourceRange = _swapchain_support.__swapchain_image_views_subresource_range__;
        _image_view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;

        int index = 0;

        for(auto &image : _swapchain_support.__swapchain_images__)  {
            _image_view_info.image = image;

            __outcome__ = vkCreateImageView(__device_components__.__device__, &_image_view_info, nullptr, &_swapchain_support.__swapchain_images_views__[index]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_TO_CREATE_IMAGE_VIEW__, &_swapchain_support.__swapchain_images_views__[index]);

            __status_messenger__(__TECMA_VK_SWAPCHAIN_IMAGE_VIEW_CREATED_WITH_SUCCESS__);

            index++;

        }

    }

    VkFormat __TECMA_ENGINE_CORE__::__find_depth_format__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, std::vector<VkFormat> depth_formats, VkImageTiling tiling, VkFormatFeatureFlags features)   {
        VkFormatProperties properties;
        int index = 0;
        for (auto& format : depth_formats) {
            vkGetPhysicalDeviceFormatProperties(__device_components__.__physical_device__, format, &properties);
        
            if (tiling == VK_IMAGE_TILING_LINEAR && (properties.linearTilingFeatures & features) == features) {
              return format;
            } else if (
                tiling == VK_IMAGE_TILING_OPTIMAL && (properties.optimalTilingFeatures & features) == features) {
              return format;
            }
        }

        throw std::runtime_error("Nie udalo sie znalezc odpowiedniego depth formatu!");

    }

    void __TECMA_ENGINE_CORE__::__create_render_pass__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)  {
        VkRenderPassCreateInfo renderpass_info{};
        VkAttachmentDescription attachment{};
        VkAttachmentReference depth_attachment_reference{};
        VkSubpassDependency dependency{};
        VkAttachmentReference color_attachment_reference{};
        VkAttachmentDescription depth_attachment{};
        VkSubpassDescription subpass{};

        depth_attachment.format = __find_depth_format__(__device_components__, {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT}, VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
        depth_attachment.samples = VK_SAMPLE_COUNT_1_BIT;
        depth_attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        depth_attachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depth_attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        depth_attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        depth_attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        depth_attachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        depth_attachment_reference.attachment = 1;
        depth_attachment_reference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        attachment.format = _swapchain_support.__parameters__.__requested_surface_format__.format;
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

        __outcome__ = vkCreateRenderPass(__device_components__.__device__, &renderpass_info, nullptr, &_swapchain_support.__render_pass__);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_RENDER_PASS__, _swapchain_support.__render_pass__);

        __status_messenger__(__TECMA_VK_RENDER_PASS_CREATED_WITH_SUCCESS__);

    }

    uint32_t __TECMA_ENGINE_CORE__::__find_memory_type__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, uint32_t type_filter, VkMemoryPropertyFlags properties) {
        VkPhysicalDeviceMemoryProperties memory_properties;
        vkGetPhysicalDeviceMemoryProperties(__device_components__.__physical_device__, &memory_properties);

        for (uint32_t i = 0; i < memory_properties.memoryTypeCount; i++) {
            if((type_filter & (1 << i)) && (memory_properties.memoryTypes[i].propertyFlags & properties) == properties) 
                return i;
        }

        // zastapie to __error_messenger__
        throw std::runtime_error("Nie udalo sie znalezc odpowiedniego memory type!");

    }

    void __TECMA_ENGINE_CORE__::__create_depth_resources__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)  {
        _swapchain_support.__depth_images__.resize(_swapchain_support.__swapchain_images__.size());
        _swapchain_support.__depth_images_views__.resize(_swapchain_support.__swapchain_images__.size());
        _swapchain_support.__depth_images_memory__.resize(_swapchain_support.__swapchain_images__.size());

        VkImageCreateInfo image_info{};
        VkImageViewCreateInfo image_view_info{};

        VkFormat depth_format = __find_depth_format__(__device_components__, {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT}, VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);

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
        image_info.extent.width = _swapchain_support.__swapchain_extent__.width;
        image_info.extent.height = _swapchain_support.__swapchain_extent__.height;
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

        for(int i = 0; i < _swapchain_support.__depth_images__.size(); i++)    {
            __outcome__ = vkCreateImage(__device_components__.__device__, &image_info, nullptr, &_swapchain_support.__depth_images__[i]);
            
            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_IMAGE__, _swapchain_support.__depth_images__[i]);

            __status_messenger__(__TECMA_VK_DEPTH_IMAGE_CREATED_WITH_SUCCESS__);

            VkMemoryAllocateInfo alloc_info{};
            VkMemoryRequirements memory_requirements{};
                
            vkGetImageMemoryRequirements(__device_components__.__device__, _swapchain_support.__depth_images__[i], &memory_requirements);
            
            alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            alloc_info.allocationSize = memory_requirements.size;
            alloc_info.memoryTypeIndex = __find_memory_type__(__device_components__, memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        
            __outcome__ = vkAllocateMemory(__device_components__.__device__, &alloc_info, nullptr, &_swapchain_support.__depth_images_memory__[i]); 

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_MEMORY_ALLOCATION__, nullptr);
            
            __status_messenger__(__TECMA_VK_MEMORY_ALLOCATED_WITH_SUCCESS__);

            __outcome__ = vkBindImageMemory(__device_components__.__device__, _swapchain_support.__depth_images__[i], _swapchain_support.__depth_images_memory__[i], 0);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_IMAGE_MEMORY_BINDING__, nullptr);

            __status_messenger__(__TECMA_VK_IMAGE_MEMORY_BINDED_WITH_SUCCESS__);

            image_view_info.image = _swapchain_support.__depth_images__[i];

            __outcome__ = vkCreateImageView(__device_components__.__device__, &image_view_info, nullptr, &_swapchain_support.__depth_images_views__[i]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_IMAGE_VIEW__, nullptr);

            __status_messenger__(__TECMA_VK_DEPTH_IMAGE_VIEW_CREATED_WITH_SUCCESS__);

        }

    }

    void __TECMA_ENGINE_CORE__::__create_frame_buffers__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support) {
        VkFramebufferCreateInfo _framebuffer_info{};
        _swapchain_support.__framebuffers__.resize(_swapchain_support.__swapchain_images__.size());

        _framebuffer_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        _framebuffer_info.pNext = nullptr;
        _framebuffer_info.flags = 0;
        _framebuffer_info.renderPass = _swapchain_support.__render_pass__;
        _framebuffer_info.width = static_cast<uint32_t>(_swapchain_support.__capabilities__.currentExtent.width);
        _framebuffer_info.height = static_cast<uint32_t>(_swapchain_support.__capabilities__.currentExtent.height);
        _framebuffer_info.layers = 1;

        for(int i = 0; i < _swapchain_support.__framebuffers__.size(); i++)   {
            std::array<VkImageView, 2> attachments = {_swapchain_support.__swapchain_images_views__[i], _swapchain_support.__depth_images_views__[i]};

            _framebuffer_info.pAttachments = attachments.data();
            _framebuffer_info.attachmentCount = static_cast<uint32_t>(attachments.size());
            
            __outcome__ = vkCreateFramebuffer(__device_components__.__device__, &_framebuffer_info, nullptr, &_swapchain_support.__framebuffers__[i]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_FRAME_BUFFER__, _swapchain_support.__framebuffers__[i]);

            __status_messenger__(__TECMA_VK_FRAME_BUFFER_CREATED_WITH_SUCCESS__);

        }

    }

    void __TECMA_ENGINE_CORE__::__create_sync_objects__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)   {
        _swapchain_support.__image_available_semaphores__.resize(__MAX_FRAMES_IN_FLIGHT__);
        _swapchain_support.__render_finished_semaphores__.resize(__MAX_FRAMES_IN_FLIGHT__);
        _swapchain_support.__fences_in_flight__.resize(__MAX_FRAMES_IN_FLIGHT__);
        _swapchain_support.__images_in_flight__.resize(_swapchain_support.__swapchain_images_views__.size(), VK_NULL_HANDLE);

        VkSemaphoreCreateInfo semaphore_info{};
        VkFenceCreateInfo fence_info{};

        semaphore_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphore_info.pNext = nullptr;
        semaphore_info.flags = 0;

        fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fence_info.pNext = nullptr;
        fence_info.flags = 0;

        for(int i = 0; i < __MAX_FRAMES_IN_FLIGHT__; i++) {
            __outcome__ = vkCreateSemaphore(__device_components__.__device__, &semaphore_info, nullptr, &_swapchain_support.__image_available_semaphores__[i]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SEMAPHORE__, _swapchain_support.__image_available_semaphores__[i]);

            __status_messenger__(__TECMA_VK_SEMAPHORE_CREATED_WITH_SUCCESS__);

            __outcome__ = vkCreateSemaphore(__device_components__.__device__, &semaphore_info, nullptr, &_swapchain_support.__render_finished_semaphores__[i]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SEMAPHORE__, _swapchain_support.__render_finished_semaphores__[i]);

            __status_messenger__(__TECMA_VK_SEMAPHORE_CREATED_WITH_SUCCESS__);

            __outcome__ = vkCreateFence(__device_components__.__device__, &fence_info, nullptr, &_swapchain_support.__fences_in_flight__[i]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_FENCE__, _swapchain_support.__fences_in_flight__[i]);

            __status_messenger__(__TECMA_VK_FENCE_CREATED_WITH_SUCCESS__);

        }

    }

    void __TECMA_ENGINE_CORE__::__acquire_next_swapchain_image__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support) {        
        vkWaitForFences(__device_components__.__device__, 1, &_swapchain_support.__fences_in_flight__[_swapchain_support.__current_frame__], VK_TRUE, UINT64_MAX);
        
        __outcome__ = vkAcquireNextImageKHR(__device_components__.__device__, _swapchain_support.__current_swapchain__, UINT64_MAX, _swapchain_support.__image_available_semaphores__[_swapchain_support.__current_frame__], VK_NULL_HANDLE, &_swapchain_support.__current_frame__);
    
    }

    void __TECMA_ENGINE_CORE__::__create_command_buffers__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkCommandBuffer> &__command_buffers__,
        VkCommandPool & __command_pool__
    ) {
        __command_buffers__.resize(__MAX_FRAMES_IN_FLIGHT__);

        VkCommandBufferAllocateInfo _command_buffer_info{};

        _command_buffer_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        _command_buffer_info.pNext = nullptr;
        _command_buffer_info.commandBufferCount = static_cast<uint32_t>(__command_buffers__.size());
        _command_buffer_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        _command_buffer_info.commandPool = __command_pool__;

        __outcome__ = vkAllocateCommandBuffers(__device_components__.__device__, &_command_buffer_info, __command_buffers__.data()); 

        if(__outcome__ != VK_SUCCESS)
            throw std::runtime_error("Fuck you and your mother fucktard!!!!\n");

    }

    void __TECMA_ENGINE_CORE__::__submit_command_buffers__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support, const VkCommandBuffer *_commandbuffer, VkQueue &_present_queue) {
        if(_swapchain_support.__images_in_flight__[_swapchain_support.__current_frame__] != VK_NULL_HANDLE) 
            __outcome__ = vkWaitForFences(__device_components__.__device__, 1, &_swapchain_support.__images_in_flight__[_swapchain_support.__current_frame__], VK_TRUE, UINT64_MAX);

        _swapchain_support.__images_in_flight__[_swapchain_support.__current_frame__] = _swapchain_support.__fences_in_flight__[_swapchain_support.__current_frame__];
    
        VkSwapchainKHR _swapchains[] = {_swapchain_support.__current_swapchain__};
        VkPresentInfoKHR present_info{};
        VkSemaphore signal_semaphores[] = {_swapchain_support.__render_finished_semaphores__[_swapchain_support.__current_frame__]};
        VkSubmitInfo submit_info{};
        VkSemaphore wait_semaphores[] = {_swapchain_support.__image_available_semaphores__[_swapchain_support.__current_frame__]};
        VkPipelineStageFlags wait_stages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        
        submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit_info.waitSemaphoreCount = 1;
        submit_info.pWaitSemaphores = wait_semaphores;
        submit_info.pWaitDstStageMask = wait_stages;
        submit_info.commandBufferCount = 1;
        submit_info.pCommandBuffers = _commandbuffer;
        submit_info.signalSemaphoreCount = 1;
        submit_info.pSignalSemaphores = signal_semaphores;
    
        __outcome__ = vkResetFences(__device_components__.__device__, 1, &_swapchain_support.__fences_in_flight__[_swapchain_support.__current_frame__]);
        
        __outcome__ = vkQueueSubmit(_present_queue, 1, &submit_info, _swapchain_support.__fences_in_flight__[_swapchain_support.__current_frame__]);
        
        present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        present_info.waitSemaphoreCount = 1;
        present_info.pWaitSemaphores = signal_semaphores;
        present_info.swapchainCount = 1;
        present_info.pSwapchains = _swapchains;
        present_info.pImageIndices = &_swapchain_support.__current_frame__;
    
        __outcome__ = vkQueuePresentKHR(_present_queue, &present_info);

        _swapchain_support.__current_frame__ = (_swapchain_support.__current_frame__ + 1) % __MAX_FRAMES_IN_FLIGHT__;
    
    }

    VkDescriptorSetLayoutBinding __TECMA_ENGINE_CORE__::__create__descriptor_sets_layouts_bindings__(VkDescriptorType _type, VkShaderStageFlags _shader_stage_flags, uint32_t _binding) {
        return VkDescriptorSetLayoutBinding{
            .binding = _binding,
            .descriptorType = _type,
            .descriptorCount = 1,
            .stageFlags = _shader_stage_flags,
            .pImmutableSamplers = nullptr,
        };

    }

    void __TECMA_ENGINE_CORE__::__create_descriptor_sets_layouts__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkDescriptorSet> &__descriptor_sets__, 
        std::vector<VkDescriptorPoolSize> &__pool_sizes__,
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__, 
        VkDescriptorType _type, 
        VkShaderStageFlags _shader_stage_flags, 
        uint32_t _binding
    )    {
        __descriptor_sets__.resize(__MAX_FRAMES_IN_FLIGHT__);
        __pool_sizes__.resize(__descriptor_sets__.size());
        VkDescriptorSetLayoutCreateInfo _descriptor_info[__descriptor_sets__.size()];
        __descriptor_sets_layouts__.resize(__descriptor_sets__.size());

        for(int i = 0; i < __descriptor_sets__.size(); i++)    {
            __pool_sizes__[i].type = _type;
            __pool_sizes__[i].descriptorCount = 1;

        }

        VkDescriptorSetLayoutBinding bindings = __create__descriptor_sets_layouts_bindings__(_type, _shader_stage_flags, _binding);

        for(int i = 0; i < __descriptor_sets__.size(); i++)    {
            _descriptor_info[i].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
            _descriptor_info[i].pNext = nullptr;
            _descriptor_info[i].pBindings = &bindings;
            _descriptor_info[i].bindingCount = 1;

            if(i == 0)
                _descriptor_info[i].flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
            else
                _descriptor_info[i].flags = 0;

            __outcome__ = vkCreateDescriptorSetLayout(__device_components__.__device__, &_descriptor_info[i], nullptr, &__descriptor_sets_layouts__[i]);

            if(__outcome__ != VK_SUCCESS)
                throw std::runtime_error("Not so FizzBuzz right now gangster");

        }

    }

    void __TECMA_ENGINE_CORE__::__create_descriptor_pool__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        VkDescriptorPool &__descriptor_pool__,
        std::vector<VkDescriptorSet> &__descriptor_sets__, 
        std::vector<VkDescriptorPoolSize> &__pool_sizes__,
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__ 
    ) {
        VkDescriptorPoolCreateInfo _pool_info{};
        
        _pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        _pool_info.pNext = nullptr;
        _pool_info.flags = 0;
        _pool_info.maxSets = __descriptor_sets__.size();
        _pool_info.poolSizeCount = __descriptor_sets__.size();
        _pool_info.pPoolSizes = __pool_sizes__.data();

        __outcome__ = vkCreateDescriptorPool(__device_components__.__device__, &_pool_info, nullptr, &__descriptor_pool__);

        if(__outcome__ != VK_SUCCESS)
            throw std::runtime_error("lmao");

    }

    void __TECMA_ENGINE_CORE__::__create_pipeline_cache__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        VkPipelineCache &__pipeline_cache__
    )  {
        VkPipelineCacheCreateInfo _cache_info{};

        _cache_info.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
        _cache_info.pNext = nullptr;
        _cache_info.initialDataSize = 0;
        _cache_info.pInitialData = nullptr;
        _cache_info.flags = 0;

        __outcome__ = vkCreatePipelineCache(__device_components__.__device__, &_cache_info, nullptr, &__pipeline_cache__);

        if(__outcome__ != VK_SUCCESS)
            throw std::runtime_error("cache aint caching buccaro");

    }

    void __TECMA_ENGINE_CORE__::__create_pipeline_layout__(
        __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, 
        std::vector<VkDescriptorSetLayout> &__descriptor_sets_layouts__,
        VkPipelineLayout &__pipeline_layout__
    ) {
        VkPipelineLayoutCreateInfo _pipeline_layout_info{};

        _pipeline_layout_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        _pipeline_layout_info.pNext = nullptr;
        _pipeline_layout_info.flags = 0;
        _pipeline_layout_info.pSetLayouts = __descriptor_sets_layouts__.data();
        _pipeline_layout_info.setLayoutCount = static_cast<uint32_t>(__descriptor_sets_layouts__.size());
        _pipeline_layout_info.pPushConstantRanges = nullptr;
        _pipeline_layout_info.pushConstantRangeCount = 0;

        __outcome__ = vkCreatePipelineLayout(__device_components__.__device__, &_pipeline_layout_info, nullptr, &__pipeline_layout__);

        if(__outcome__ != VK_SUCCESS)
            throw std::runtime_error("pipeline layout aint as fine as you lad!");

    }

    void __TECMA_ENGINE_CORE__::__create_graphics_pipeline__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_GRAPHICS_PIPELINE_CREATION_COMPONENTS__ &_graphics_pipeline_components, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)    {
        __create_descriptor_sets_layouts__(
            __device_components__, 
            _graphics_pipeline_components.__descriptor_sets__, 
            _graphics_pipeline_components.__pool_sizes__, 
            _graphics_pipeline_components.__descriptor_sets_layouts__, 
            VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 
            VK_SHADER_STAGE_VERTEX_BIT, 
            0
        );
        __create_descriptor_pool__(
            __device_components__,
            _graphics_pipeline_components.__descriptor_pool__,
            _graphics_pipeline_components.__descriptor_sets__,
            _graphics_pipeline_components.__pool_sizes__,
            _graphics_pipeline_components.__descriptor_sets_layouts__
        );
        __create_pipeline_cache__(
            __device_components__,
            _graphics_pipeline_components.__pipeline_cache__ 
        );
        __create_pipeline_layout__(
            __device_components__,
            _graphics_pipeline_components.__descriptor_sets_layouts__,
            _graphics_pipeline_components.__pipeline_layout__
        );
        
        VkGraphicsPipelineCreateInfo _pipeline_info{};

        _pipeline_info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;


    }

    void __TECMA_ENGINE_CORE__::__create_compute_pipeline__(__TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__device_components__, __TECMA_VK_COMPUTE_PIPELINE_CREATION_COMPONENTS__ &_compute_pipeline_components, __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &_swapchain_support)    {
        __create_descriptor_sets_layouts__(
            __device_components__, 
            _compute_pipeline_components.__descriptor_sets__, 
            _compute_pipeline_components.__pool_sizes__, 
            _compute_pipeline_components.__descriptor_sets_layouts__, 
            VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 
            VK_SHADER_STAGE_VERTEX_BIT, 
            0
        );
        __create_descriptor_pool__(
            __device_components__,
            _compute_pipeline_components.__descriptor_pool__,
            _compute_pipeline_components.__descriptor_sets__,
            _compute_pipeline_components.__pool_sizes__,
            _compute_pipeline_components.__descriptor_sets_layouts__
        );
        __create_pipeline_cache__(
            __device_components__,
            _compute_pipeline_components.__pipeline_cache__ 
        );
        __create_pipeline_layout__(
            __device_components__,
            _compute_pipeline_components.__descriptor_sets_layouts__,
            _compute_pipeline_components.__pipeline_layout__
        );

        VkComputePipelineCreateInfo _pipeline_info{};

        _pipeline_info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
        _pipeline_info.pNext = nullptr;
        _pipeline_info.flags = 0;
        _pipeline_info.layout = _compute_pipeline_components.__pipeline_layout__;
        _pipeline_info.basePipelineIndex = -1;

    }

            
    void __TECMA_ENGINE_CORE__::__error_messenger__(__TECMA_ENGINE_ERROR_FLAGS__ _flag, void* _pointer_to_failure) {
        if(_flag == __TECMA_GLFW_FAILED_INIT__) { throw std::runtime_error("glfw init failed!"); } 
        else if(_flag == __TECMA_GLFW_FAILED_WINDOW_CREATION__) { throw std::runtime_error("GLFWwindow creation failed!"); }
        else if(_flag == __TECMA_VK_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__) { throw std::runtime_error("val layers enabled but not present!"); }
        else if(_flag == __TECMA_VK_VALIDATION_LAYERS_NOT_SUPPORTED__) { throw std::runtime_error("val layers not supported!"); }
        else if(_flag == __TECMA_VK_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__) { throw std::runtime_error("instance ext not supported!"); }
        else if(_flag == __TECMA_VK_NO_INSTANCE_EXTENSIONS__) { throw std::runtime_error("no instance extensions!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_INSTANCE__) { throw std::runtime_error("failed to create instance!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_SURFACE__) { throw std::runtime_error("failed to create surface!"); }
        else if(_flag == __TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__) { throw std::runtime_error("physical device not present!"); }
        else if(_flag == __TECMA_VK_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__) { throw std::runtime_error("not all device ext supported!"); }
        else if(_flag == __TECMA_VK_NO_DEVICE_EXTENSIONS_PRESENT__) { throw std::runtime_error("device extensions not present!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_DEVICE__) { throw std::runtime_error("failed to create device!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_COMMAND_POOL__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_SWAPCHAIN__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_FAILED_RECREATION_OF_SWAPCHAIN__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_FAILED_DESTRUCTION_OF_SWAPCHAIN__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_NO_PRESENT_MODE_PRESENT__) { throw std::runtime_error("there are no presents modes available!"); }
        else if(_flag == __TECMA_VK_NO_SURFACE_FORMAT_PRESENT__) { throw std::runtime_error("there are no surface formats available!"); }
        else if(_flag == __TECMA_VK_FAILED_TO_GET_PHYSICAL_DEVICE_CAPABILITES__) { throw std::runtime_error("failed to get physical device capabilities!"); }
        else if(_flag == __TECMA_VK_FAILED_TO_GET_SWAPCHAIN_IMAGES__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_NO_SWAPCHAIN_IMAGES_PRESENT__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_FAILED_TO_CREATE_IMAGE_VIEW__) { throw std::runtime_error(""); }
        else if(_flag == __TECMA_VK_NO_QUEUE_FAMILY_PROPERTIES__) { throw std::runtime_error("no queue family properties!"); }
        else if(_flag == __TECMA_VK_FAILED_TO_GET_SURFACE_SUPPORT__) { throw std::runtime_error("failed to get surface support!"); }
        else if(_flag == __TECMA_VK_FAILED_TO_GET_QUEUES_CREATE_INFOS__) { throw std::runtime_error("failed to get queues create infos!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_RENDER_PASS__) { throw std::runtime_error("failed to create VkRenderPass!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_IMAGE__) { throw std::runtime_error("failed to create image!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_IMAGE_VIEW__) { throw std::runtime_error("failed to create image view!"); }
        else if(_flag == __TECMA_VK_FAILED_MEMORY_ALLOCATION__) { throw std::runtime_error("failed to allocate memory!"); }
        else if(_flag == __TECMA_VK_FAILED_IMAGE_MEMORY_BINDING__) { throw std::runtime_error("failed to bind image memory!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_IMAGE__) { throw std::runtime_error("failed to create depth image!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_IMAGE_VIEW__) { throw std::runtime_error("failed to create depth image view!"); }
        else if(_flag == __TECMA_VK_FAILED_MEMORY_ALLOCATION__) { throw std::runtime_error("failed to allocate image memory!"); }
        else if(_flag == __TECMA_VK_FAILED_IMAGE_MEMORY_BINDING__) { throw std::runtime_error("failed to bind memory!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_FENCE__) { throw std::runtime_error("failed to create fence!"); }
        else if(_flag == __TECMA_VK_FAILED_CREATION_OF_SEMAPHORE__) { throw std::runtime_error("failed to create semaphore!"); }
        else { throw std::runtime_error("[ Error: ] : [ unknown ] : [ unkown error has occured! ]"); }

    }

    void __TECMA_ENGINE_CORE__::__warning_messenger__(__TECMA_ENGINE_WARNING_FLAGS__ flag)   {

    }

    void __TECMA_ENGINE_CORE__::__status_messenger__(__TECMA_ENGINE_STATUS_FLAGS__ flag)   {
        if(flag == __TECMA_GLFW_WINDOW_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ GLFWwindow ] : [ GLFWwindow created with success ]\n");
        else if(flag == __TECMA_VK_INSTANCE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkInstance ] : [ VkInstance created with success ]\n");
        #if defined(__WIN32) || defined(__WIN64)    
        else if(flag == __TECMA_VK_WIN32_SURFACE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkSurfaceKHR ] : [ VkSurfaceKHR for inferior os created with success ]\n");    
        #elif defined(__linux__)
        else if(flag == __TECMA_VK_XLIB_SURFACE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkSurfaceKHR ] : [ VkSurfaceKHR for linux created with success ]\n");        
        #endif    
        else if(flag == __TECMA_VK_DEVICE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkDevice ] : [ VkDevice created with success ]\n");
        else if(flag == __TECMA_VK_COMMAND_POOL_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkCommandPool ] : [ VkCommandPool created with success ]\n");
        else if(flag == __TECMA_VK_SWAPCHAIN_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkSwapchainKHR ] : [ VkSwapchainKHR created with success ]\n");
        else if(flag == __TECMA_VK_SWAPCHAIN_IMAGE_VIEW_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkImageView ] : [ VkImageView created with success ]\n");
        else if(flag == __TECMA_VK_QUEUE_GRAPHICS_GOT_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkQueue ] : [ graphics VkQueue got with success ]\n");
        else if(flag == __TECMA_VK_QUEUE_COMPUTE_GOT_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkQueue ] : [ compute VkQueue got with success ]\n");
        else if(flag == __TECMA_VK_QUEUE_TRANSFER_GOT_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkQueue ] : [ transfer VkQueue got with success ]\n");
        else if(flag == __TECMA_VK_RENDER_PASS_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkRenderPass ] : [ VkRenderPass created with success ]\n");
        else if(flag == __TECMA_VK_DEPTH_IMAGE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkImage ] : [ depth VkImage created with success ]\n");    
        else if(flag == __TECMA_VK_DEPTH_IMAGE_VIEW_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkImageView ] : [ depth VkImageView created with success ]\n");    
        else if(flag == __TECMA_VK_IMAGE_MEMORY_BINDED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkDeviceMemory ] : [ image VkDeviceMemory binded with success ]\n");    
        else if(flag == __TECMA_VK_MEMORY_ALLOCATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkDeviceMemory ] : [ VkDeviceMemory allocated with success ]\n");       
        else if(flag == __TECMA_VK_FRAME_BUFFER_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkFramebuffer ] : [ VkFramebuffer created with success ]\n");
        else if(flag == __TECMA_VK_FENCE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkFence ] : [ VkFence created with success ]\n");
        else if(flag == __TECMA_VK_SEMAPHORE_CREATED_WITH_SUCCESS__)
            printf("[ SUCCESS ] : [ VkSemaphore ] : [ VkSemaphore created with success ]\n");
            
    }

};