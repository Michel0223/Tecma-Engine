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

    void __TECMA_ENGINE_CORE__::__init_core__() {
        if(!__core_iniciated__) {


            __core_iniciated__ = true;

        }
        else
            __warning_messenger__(__TECMA_ENGINE_CORE_ALREADY_INICIATED__);

    }

    void __TECMA_ENGINE_CORE__::__add_device__(__TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ flags, VkDevice &_device, uint32_t &_current_device_count)   {
        if(_current_device_count < __engine_available_devices__.size()) {
            VkPhysicalDeviceFeatures _physical_device_features{};
            
            vkGetPhysicalDeviceFeatures(__engine_available_devices__[__engine_available_devices__.size() - 1], &_physical_device_features);
            
            __create_device__(_device, __engine_available_devices__[__engine_available_devices__.size() - 1], _physical_device_features,);

        }
        else
            __warning_messenger__(__TECMA_ENGINE_CANT_ADD_MORE_THAN_CURRENT_PHYSICAL_DEVICES_COUNT__);

    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__create_window__(int _width, int _height, const char* _title, GLFWwindow* _window) {
        if(!glfwInit())
            __error_messenger__(__TECMA_GLFW_FAILED_INIT__, nullptr);

        _window = glfwCreateWindow(_width, _height, _title, nullptr, nullptr);

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        if(!_window)
            __error_messenger__(__TECMA_GLFW_FAILED_WINDOW_CREATION__, _window);


    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__check_for_required_instance_extensions__()    {
        uint32_t _required_extensions_count = 0;

        const char** extensions = glfwGetRequiredInstanceExtensions(&_required_extensions_count);

        if(_required_extensions_count == 0)
            __error_messenger__(__TECMA_GLFW_NO_INSTANCE_EXTENSIONS__, nullptr);

        uint32_t _instance_extensions_count = 0;

        __outcome__ = vkEnumerateInstanceExtensionProperties(nullptr, &_instance_extensions_count, nullptr);

        if(_instance_extensions_count == 0 || _instance_extensions_count < _required_extensions_count || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_INSTANCE_EXTENSIONS__, nullptr);

        std::vector<VkExtensionProperties> _available_extensions(_instance_extensions_count);

        vkEnumerateInstanceExtensionProperties(nullptr, &_instance_extensions_count, _available_extensions.data());

        int _suported_extensions_count = 0;

        for(auto& extension : _available_extensions)    {
            for(int i = 0; i < _required_extensions_count; i++)
                if(extension.extensionName == extensions[i])
                    __required_instance_extensions__.push_back(extension.extensionName);

        }

        if(__required_instance_extensions__.size() != _required_extensions_count)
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
                    if(_available_layers[i].layerName == __validation_layers__[j])
                        _supported_layer_count++;

            }

            if(_supported_layer_count != __validation_layers__.size() || __outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_VALIDATION_LAYERS_NOT_SUPPORTED__, nullptr);

        }
    #endif

    // CHECK

    void __TECMA_ENGINE_CORE__::__create_instance__(VkInstance &_instance, void* _p_next, VkInstanceCreateFlags _flags)  {
        VkInstanceCreateInfo _instance_info{};

        _instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        _instance_info.pNext = nullptr;
        _instance_info.flags = 0;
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

        __outcome__ = vkCreateInstance(&_instance_info, nullptr, &_instance);

        if(__outcome__ != VK_SUCCESS)   
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_INSTANCE__, _instance);

    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__create_window_surface(VkSurfaceKHR &_surface, VkInstance &_instance, GLFWwindow* _window, void* _p_next, VkInstanceCreateFlags _flags) {
        #if defined(__WIN32) || (__WIN64)
            VkWin32SurfaceCreateInfoKHR win32_surface_info{};

            win32_surface_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
            win32_surface_info.pNext = _p_next;
            win32_surface_info.flags = _flags;
            win32_surface_info.hwnd = glfwGetWin32Window(_window);
            win32_surface_info.hinstance = GetModuleHandle(nullptr);

            __outcome__ = vkCreateWin32SurfaceKHR(_instance, &win32_surface_info, nullptr, &_surface);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SURFACE__, _surface);

        #elif defined(__linux__)
            VkXlibSurfaceCreateInfoKHR xlib_surface_info{};

            xlib_surface_info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            xlib_surface_info.pNext = _p_next;
            xlib_surface_info.flags = _flags;
            xlib_surface_info.dpy = XOpenDisplay(nullptr);
            xlib_surface_info.window = glfwGetX11Window (_window);

            __outcome__ = vkCreateXlibSurfaceKHR(_instance, &xlib_surface_info, nullptr, &_surface);

            if(__outcome__!= VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SURFACE__, _surface);
            
        #endif

    }

    // CHECK

    void __TECMA_ENGINE_CORE__::__pick_physical_device__(VkPhysicalDevice &_physical_device, VkInstance &_instance)    {
        uint32_t _device_count = 0;

        __outcome__ = vkEnumeratePhysicalDevices(_instance, &_device_count, nullptr);

        if(_device_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__, _physical_device);

        __engine_available_devices__.resize(_device_count);

        __outcome__ = vkEnumeratePhysicalDevices(_instance, &_device_count, __engine_available_devices__.data());

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PHYSICAL_DEVICE_PRESENT__, _physical_device);

        _physical_device = __engine_available_devices__[0];

    }

    void __TECMA_ENGINE_CORE__::__check_for_device_required_extensions__(VkPhysicalDevice &_physical_device)    {
        uint32_t _device_extensions_count = 0;

        __outcome__ = vkEnumerateDeviceExtensionProperties(_physical_device, nullptr, &_device_extensions_count, nullptr);

        if(_device_extensions_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_DEVICE_EXTENSIONS_PRESENT__, nullptr);

        std::vector<VkExtensionProperties> _available_extensions(_device_extensions_count);

        __outcome__ = vkEnumerateDeviceExtensionProperties(_physical_device, nullptr, &_device_extensions_count, _available_extensions.data());

        int _supported_extensions_count = 0;

        for(auto& extension : _available_extensions)    {
           for(int i = 0; i < __required_device_extensions__.size(); i++)    
                if(extension.extensionName == __required_device_extensions__[i])
                    _supported_extensions_count++;

        }

        if(__required_device_extensions__.size() != _supported_extensions_count || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__, nullptr);

    }

    // tu bedzie mordor

    std::vector<VkDeviceQueueCreateInfo> __TECMA_ENGINE_CORE__::__get_queues_create_infos__(const VkPhysicalDevice &_physical_device, __TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ &_flags)  {
        uint32_t _queue_family_properties_count = 0;
        
        vkGetPhysicalDeviceQueueFamilyProperties(_physical_device, &_queue_family_properties_count, nullptr);

        VkDeviceQueueCreateInfo lol{};

        if(_queue_family_properties_count == 0)
            __error_messenger__(__TECMA_VK_NO_QUEUE_FAMILY_PROPERTIES__, nullptr);

        std::vector<VkQueueFamilyProperties> _queue_family_properties(_queue_family_properties_count);

        vkGetPhysicalDeviceQueueFamilyProperties(_physical_device, &_queue_family_properties_count, _queue_family_properties.data());

        for(auto& queue_family_property : _queue_family_properties) {


        }

    }

    void __TECMA_ENGINE_CORE__::__create_device__(VkDevice &_device, VkPhysicalDevice &_physical_device, VkPhysicalDeviceFeatures &_physical_device_features, std::vector<VkDeviceQueueCreateInfo> &_queues_create_info, void* _p_next, VkInstanceCreateFlags _flags)    {
        VkDeviceCreateInfo _device_info{};

        _device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        _device_info.pNext = _p_next;
        _device_info.flags = _flags;

        #ifdef NDEBUG
            _device_info.ppEnabledLayerNames = nullptr;
            _device_info.enabledLayerCount = 0
        #else
            _device_info.ppEnabledLayerNames = __validation_layers__.data();
            _device_info.enabledLayerCount = static_cast<uint32_t>(__validation_layers__.size());
        #endif
        
        __check_for_device_required_extensions__(_physical_device);

        _device_info.ppEnabledExtensionNames = __required_device_extensions__.data();
        _device_info.enabledExtensionCount = static_cast<uint32_t>(__required_device_extensions__.size());

        vkGetPhysicalDeviceFeatures(_physical_device, &_physical_device_features);

        _device_info.pEnabledFeatures = &_physical_device_features;
        _device_info.pQueueCreateInfos = _queues_create_info.data();
        _device_info.queueCreateInfoCount = static_cast<uint32_t>(_queues_create_info.size());

    }

    void __TECMA_ENGINE_CORE__::__create_comand_pool__(VkDevice &_device, VkCommandPool &_commandpool, void* _p_next, VkCommandPoolCreateFlags &_flags, uint32_t &_queue_family_index)    {
        VkCommandPoolCreateInfo _command_pool_info{};

        _command_pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        _command_pool_info.pNext = _p_next;
        _command_pool_info.flags = _flags;
        _command_pool_info.queueFamilyIndex = _queue_family_index;

        __outcome__ = vkCreateCommandPool(_device, &_command_pool_info, nullptr, &_commandpool);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_COMMAND_POOL__, &_commandpool);

    }

    VkSurfaceFormatKHR __TECMA_ENGINE_CORE__::__get_surface_format__(VkPhysicalDevice &_physcial_device, VkSurfaceFormatKHR &_requested_surface_format, VkSurfaceKHR &_surface) {
        uint32_t _surface_formats_count = 0;

        __outcome__ = vkGetPhysicalDeviceSurfaceFormatsKHR(_physcial_device, _surface, &_surface_formats_count, nullptr);

        if(_surface_formats_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SURFACE_FORMAT_PRESENT__, nullptr);

        std::vector<VkSurfaceFormatKHR> _surface_formats(_surface_formats_count);

        __outcome__ = vkGetPhysicalDeviceSurfaceFormatsKHR(_physcial_device, _surface, &_surface_formats_count, _surface_formats.data());

        if(_surface_formats.size() == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SURFACE_FORMAT_PRESENT__, nullptr);

        for(auto& surface_format : _surface_formats)    {
            if(surface_format.format == _requested_surface_format.format && surface_format.colorSpace == _requested_surface_format.colorSpace)                
                return _requested_surface_format;

        }

        __error_messenger__(__TECMA_VK_REQUESTED_SURFACE_FORMAT_NOT_SUPPORTED__, nullptr);

        return  VkSurfaceFormatKHR{VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};

    }

    VkPresentModeKHR __TECMA_ENGINE_CORE__::__get_present_mode__(VkPhysicalDevice &_physical_device, VkPresentModeKHR &_requested_present_mode, VkSurfaceKHR &_surface) {
        uint32_t _present_mode_count = 0;
        
        __outcome__ = vkGetPhysicalDeviceSurfacePresentModesKHR(_physical_device, _surface, &_present_mode_count, nullptr);
        
        if(_present_mode_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PRESENT_MODE_PRESENT__, nullptr);

        std::vector<VkPresentModeKHR> _present_modes(_present_mode_count);

        __outcome__ = vkGetPhysicalDeviceSurfacePresentModesKHR(_physical_device, _surface, &_present_mode_count, _present_modes.data());

        if(_present_modes.size() == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_PRESENT_MODE_PRESENT__, nullptr);

        for(auto& present_mode : _present_modes)    {
            if(present_mode == _requested_present_mode)
                return _requested_present_mode;

        }

        __error_messenger__(__TECMA_VK_REQUESTED_PRESENT_MODE_NOT_SUPPORTED__, &_requested_present_mode);

        return VkPresentModeKHR{ VK_PRESENT_MODE_FIFO_KHR };

    }

    __TECMA_ENGINE_CORE__::__TECMA_ENGINE_SWAPCHAIN_SUPPORT__ __TECMA_ENGINE_CORE__::__create_swapchain_support__(VkPhysicalDevice &_physical_device, VkPresentModeKHR &_requested_present_mode, VkSurfaceFormatKHR &_requested_surface_format, VkSurfaceKHR &_surface, uint32_t &_image_array_layers, VkSharingMode &_sharing_mode, VkImageUsageFlags &_image_usage_flags, VkBool32 &_is_clipped, VkCompositeAlphaFlagBitsKHR &_composite_alpha)   {
        VkSurfaceCapabilitiesKHR _capabilities{};

        __outcome__ = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(_physical_device, _surface, &_capabilities);

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_TO_GET_PHYSICAL_DEVICE_CAPABILITES__, &_capabilities);

        return __TECMA_ENGINE_CORE__::__TECMA_ENGINE_SWAPCHAIN_SUPPORT__ { 
            __get_surface_format__(_physical_device, 
                _requested_surface_format, 
                _surface),
            _capabilities.maxImageCount + 1,
            _image_array_layers,
            _capabilities.currentExtent,
            _sharing_mode,
            __get_present_mode__(_physical_device, 
                _requested_present_mode, 
                _surface),
            _image_usage_flags,
            _capabilities.currentTransform,
            _is_clipped,
            _composite_alpha
        };

    }

    void __TECMA_ENGINE_CORE__::__create_swapchain__(VkDevice &_device, VkSwapchainKHR &_current_swapchain, void* _p_next, VkInstanceCreateFlags _flags, VkSurfaceKHR &_surface, VkSwapchainKHR &_old_swapchain, std::vector<uint32_t> &_queue_family_indices, __TECMA_ENGINE_SWAPCHAIN_SUPPORT__ &_swapchain_support)   {
        VkSwapchainCreateInfoKHR _swapchain_info{};

        _swapchain_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        _swapchain_info.pNext = _p_next;
        _swapchain_info.flags = _flags;
        _swapchain_info.surface = _surface;
        _swapchain_info.oldSwapchain = _old_swapchain;
        _swapchain_info.pQueueFamilyIndices = _queue_family_indices.data();
        _swapchain_info.queueFamilyIndexCount = static_cast<uint32_t>(_queue_family_indices.size());
        _swapchain_info.imageFormat = _swapchain_support._surface_format.format;
        _swapchain_info.imageColorSpace = _swapchain_support._surface_format.colorSpace;
        _swapchain_info.imageArrayLayers = _swapchain_support._image_array_layers;
        _swapchain_info.minImageCount = _swapchain_support._min_image_count;
        _swapchain_info.imageSharingMode = _swapchain_support._sharing_mode;
        _swapchain_info.presentMode = _swapchain_support._present_mode;
        _swapchain_info.imageUsage = _swapchain_support._image_usage_flags;
        _swapchain_info.preTransform = _swapchain_support._tranform;
        _swapchain_info.clipped = _swapchain_support._is_clipped;
        _swapchain_info.compositeAlpha = _swapchain_support._composite_alpha;
        _swapchain_info.imageExtent = _swapchain_support._window_extent;

        if(_old_swapchain == VK_NULL_HANDLE)    {
            __outcome__ = vkCreateSwapchainKHR(_device, &_swapchain_info, nullptr, &_current_swapchain);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_CREATION_OF_SWAPCHAIN__, _current_swapchain);

        }
        else    {
            VkSwapchainKHR _new_swapchain = VK_NULL_HANDLE;

            __outcome__ = vkCreateSwapchainKHR(_device, &_swapchain_info, nullptr, &_new_swapchain);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_RECREATION_OF_SWAPCHAIN__, _new_swapchain);

            vkDeviceWaitIdle(_device);

            vkDestroySwapchainKHR(_device, _current_swapchain, nullptr);
            
            if(_current_swapchain != VK_NULL_HANDLE)
                __error_messenger__(__TECMA_VK_FAILED_DESTRUCTION_OF_SWAPCHAIN__, _current_swapchain);

            _current_swapchain = _new_swapchain;

        }

    }

    //std::vector<VkImage> &_images, std::vector<VkImageView> &_images_views

    void __TECMA_ENGINE_CORE__::__create_swapchain_image_views__(VkDevice &_device, VkSwapchainKHR &_swapchain, void* _p_next, VkImageViewCreateFlags &_flags, VkFormat &_image_format, VkImageSubresourceRange &_subresource_range, VkComponentMapping &_components, VkImageViewType &_image_view_type, std::vector<VkImage> &_images, std::vector<VkImageView> &_images_views)  {
        uint32_t _swapchain_image_count = 0;

        __outcome__ = vkGetSwapchainImagesKHR(_device, _swapchain, &_swapchain_image_count, nullptr);

        if(_swapchain_image_count == 0 || __outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_NO_SWAPCHAIN_IMAGES_PRESENT__, nullptr);

        _images.resize(_swapchain_image_count);

        __outcome__ = vkGetSwapchainImagesKHR(_device, _swapchain, &_swapchain_image_count, _images.data());

        if(__outcome__ != VK_SUCCESS)
            __error_messenger__(__TECMA_VK_FAILED_TO_GET_SWAPCHAIN_IMAGES__, _images.data());
    
        _images_views.resize(_swapchain_image_count);

        VkImageViewCreateInfo _image_view_info{};

        _image_view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        _image_view_info.pNext = _p_next;
        _image_view_info.flags = _flags;
        _image_view_info.format = _image_format;
        _image_view_info.subresourceRange = _subresource_range;
        _image_view_info.components = _components;
        _image_view_info.viewType = _image_view_type;

        int index = 0;

        for(auto &image : _images)  {
            _image_view_info.image = image;

            __outcome__ = vkCreateImageView(_device, &_image_view_info, nullptr, &_images_views[index]);

            if(__outcome__ != VK_SUCCESS)
                __error_messenger__(__TECMA_VK_FAILED_TO_CREATE_IMAGE_VIEW__, &_images_views[index]);

            index++;

        }

    }

    // pozniej to rozszerze eloooo

    void __TECMA_ENGINE_CORE__::__error_messenger__(__TECMA_ENGINE_ERROR_FLAGS__ _flag, void* _pointer_to_failure) {

    }

    void __warning_messenger(__TECMA_ENGINE_WARNING_FLAGS__ flag)   {

    }
            

};