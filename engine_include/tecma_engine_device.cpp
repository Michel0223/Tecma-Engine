#include "tecma_engine_device.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA_ENGINE_DEVICE__::__TECMA_ENGINE_DEVICE__(__TECMA_VK_DEVICE_PARAMETERS__ _device_parameters)  {
        __device_components__.__parameters__ = _device_parameters;
        
    }

    __TECMA_ENGINE_DEVICE__::~__TECMA_ENGINE_DEVICE__ ()    {
        

    }

    __TECMA_VK_DEVICE_CREATION_COMPONENTS__ &__TECMA_ENGINE_DEVICE__::__get_device_components__() { return __device_components__; }

};

/*

namespace __TECMA_ENGINE__  {
    tecma_engine_device::tecma_engine_device(GLFWwindow *_window, VkSurfaceFormatKHR requested_format, VkPresentModeKHR requested_present_mode)  {
        create_instance();
        create_surface(_window);
        pick_device();
        init_physical_device_dependencies(requested_format, requested_present_mode);
        init_queue_create_infos();
        create_device();
        create_command_pool();

        tecma_engine_status_messenger::load_vulkan_dependencies(_device);
        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_DEVICE);

    }

    void tecma_engine_device::create_image_with_info(const VkImageCreateInfo &image_info, VkMemoryPropertyFlags properties, VkImage &image, VkDeviceMemory &image_memory) {
        tecma_engine_status_messenger::vulkan_component_status(image, vkCreateImage(_device, &image_info, nullptr, &image), VK_OBJECT_TYPE_IMAGE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
            
        VkMemoryAllocateInfo alloc_info{};
        VkMemoryRequirements memory_requirements{};
            
        vkGetImageMemoryRequirements(_device, image, &memory_requirements);
    
        alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        alloc_info.allocationSize = memory_requirements.size;
        alloc_info.memoryTypeIndex = tecma_engine_buffer::find_memory_type(_physical_device, memory_requirements.memoryTypeBits, properties);
    
        tecma_engine_status_messenger::vulkan_component_status(image_memory, vkAllocateMemory(_device, &alloc_info, nullptr, &image_memory), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_ALLOCATE); 
        tecma_engine_status_messenger::vulkan_component_status(image_memory, vkBindImageMemory(_device, image, image_memory, 0), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_BIND);
      
    }

    void tecma_engine_device::clean_device_class()   {
        vkDestroyCommandPool(_device, _command_pool, nullptr);
        vkDestroyDevice(_device, nullptr);
        vkDestroySurfaceKHR(_instance, _surface, nullptr);
        vkDestroyInstance(_instance, nullptr);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_DEVICE);

    }

    const VkInstance &tecma_engine_device::get_instance() const { return _instance; }
    const VkSurfaceKHR &tecma_engine_device::get_surface() const { return _surface; }
    const VkPhysicalDevice &tecma_engine_device::get_physical_device() const { return _physical_device; }
    const VkDevice &tecma_engine_device::get_device() const { return _device; }
    const VkSurfaceCapabilitiesKHR &tecma_engine_device::get_capabilities() const { return _capabilities; }
    const VkSurfaceFormatKHR &tecma_engine_device::get_format() const { return _format; }
    const VkPresentModeKHR &tecma_engine_device::get_present_mode() const { return _present_mode; }
    const VkCommandPool &tecma_engine_device::get_command_pool() const { return _command_pool; }
    const VkQueue &tecma_engine_device::get_graphics_queue() const { return _graphics_queue; }
    const VkQueue &tecma_engine_device::get_compute_queue() const { return _compute_queue; }
    const VkQueue &tecma_engine_device::get_raytracing_queue() const { return _raytracing_queue; }
    const VkQueue &tecma_engine_device::get_present_queue() const { return _present_queue; }
    const uint32_t &tecma_engine_device::get_graphics_index() const { return _graphics_index; }
    const uint32_t &tecma_engine_device::get_compute_index() const { return _compute_index; }
    const uint32_t &tecma_engine_device::get_raytracing_index() const { return _raytracing_index;}
    const uint32_t &tecma_engine_device::get_present_index() const { return _present_index;}
    std::vector<uint32_t> tecma_engine_device::get_queue_family_indices() { return { _graphics_index, _compute_index, _raytracing_index }; }

    bool tecma_engine_device::window_gone()  {
        update_capabilities(); 

        if(_capabilities.currentExtent.width == 0 || _capabilities.currentExtent.height == 0 )
            return true;

        return false;

    }

    void tecma_engine_device::create_instance()  {
        VkInstanceCreateInfo _instance_info{};

        _instance_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        _instance_info.pNext = nullptr;
        _instance_info.flags = 0;
        
        if(!_validation_layers) {
            _instance_info.ppEnabledLayerNames = nullptr;
            _instance_info.enabledLayerCount = 0;

        }
        else if(are_instance_layers_supported() && _validation_layers)   {
            _instance_info.ppEnabledLayerNames = _required_layers.data();
            _instance_info.enabledLayerCount = static_cast<uint32_t>(_required_layers.size());            

        }

        if(are_instance_extensions_supported())  {
            _instance_info.ppEnabledExtensionNames = _instance_extensions.data();
            _instance_info.enabledExtensionCount = static_cast<uint32_t>(_instance_extensions.size());

        }

        VkApplicationInfo app_info{};

        app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        app_info.pNext = nullptr;
        app_info.apiVersion = VK_API_VERSION_1_4;
        app_info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        app_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        app_info.pEngineName = ENGINE_NAME;
        app_info.pApplicationName = APPLICATION_NAME;

        _instance_info.pApplicationInfo = &app_info;

        tecma_engine_status_messenger::vulkan_component_status(_instance, vkCreateInstance(&_instance_info, nullptr, &_instance), VK_OBJECT_TYPE_INSTANCE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
        
    }

    void tecma_engine_device::create_surface(GLFWwindow *_window)  {
        #if defined(__WIN32) || (__WIN64)
            VkWin32SurfaceCreateInfoKHR win32_surface_info{};

            win32_surface_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
            win32_surface_info.pNext = nullptr;
            win32_surface_info.flags = 0;
            win32_surface_info.hwnd = glfwGetWin32Window(_window);
            win32_surface_info.hinstance = GetModuleHandle(nullptr);

            tecma_engine_status_messenger::vulkan_component_status(_surface, vkCreateWin32SurfaceKHR(_instance, &win32_surface_info, nullptr, &_surface), VK_OBJECT_TYPE_SURFACE_KHR, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
        #elif defined(__linux__)
            VkXlibSurfaceCreateInfoKHR xlib_surface_info{};

            xlib_surface_info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            xlib_surface_info.pNext = nullptr;
            xlib_surface_info.flags = 0;
            xlib_surface_info.dpy = XOpenDisplay(nullptr);
            xlib_surface_info.window = glfwGetX11Window (_window);

            tecma_engine_status_messenger::vulkan_component_status(_surface, vkCreateXlibSurfaceKHR(_instance, &xlib_surface_info, nullptr, &_surface), VK_OBJECT_TYPE_SURFACE_KHR, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
        #endif

    }

    void tecma_engine_device::pick_device() {
        uint32_t physical_device_count = 0;
        
        vkEnumeratePhysicalDevices(_instance, &physical_device_count, nullptr);
        
        if(physical_device_count == 0)  {
            throw std::runtime_error("Nie wykryto zadnego VkPhysicalDevice!");

        }

        std::vector<VkPhysicalDevice> physical_devices(physical_device_count);

        vkEnumeratePhysicalDevices(_instance, &physical_device_count, physical_devices.data());

        _physical_device = physical_devices[0];

        vkGetPhysicalDeviceProperties(_physical_device, &_properties);

    }

    void tecma_engine_device::update_capabilities()  {
        if(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(_physical_device, _surface, &_capabilities) != VK_SUCCESS)
            throw std::runtime_error("Nie udalo sie uzyskac VkSurfaceCapabilitiesKHR!");
            
    }

    void tecma_engine_device::init_physical_device_dependencies(VkSurfaceFormatKHR &requested_format, VkPresentModeKHR &requested_present_mode)   {
        if(is_surface_format_available(requested_format) && is_present_mode_available(requested_present_mode))  {
            vkGetPhysicalDeviceFeatures(_physical_device, &_features);
            
            if(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(_physical_device, _surface, &_capabilities) != VK_SUCCESS)
                throw std::runtime_error("Nie udalo sie uzyskac VkSurfaceCapabilitiesKHR!");
            
        }
        else    {
            std::cout << is_surface_format_available(requested_format) << " " << is_present_mode_available(requested_present_mode) <<std::endl;
            throw std::runtime_error("Nie udalo sie zaainicjowac komponentow VkPhysicalDevice!");

        }

    }

    void tecma_engine_device::init_queue_create_infos() {
        uint32_t queue_properties_count = 0;

        vkGetPhysicalDeviceQueueFamilyProperties(_physical_device, &queue_properties_count, nullptr);

        if(queue_properties_count == 0) 
            throw std::runtime_error("Nie udalo sie uzyskac VkQueueFamilyProperties!");
        
        std::vector<VkQueueFamilyProperties> queue_family_properties(queue_properties_count);

        vkGetPhysicalDeviceQueueFamilyProperties(_physical_device, &queue_properties_count, queue_family_properties.data());

        uint32_t index = 0;

        const float queue_priority = 1.0f;

        VkBool32 supported = VK_FALSE;

        for(auto& properties : queue_family_properties) {
            vkGetPhysicalDeviceSurfaceSupportKHR(_physical_device, index, _surface, &supported);

            if(supported && _present_index == -1)
                _present_index = index;

            if(properties.queueFlags & VK_QUEUE_GRAPHICS_BIT && _graphics_index == -1)   {
                _graphics_index = index;
            
                _queue_create_infos.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = static_cast<uint32_t>(index),
                        .queueCount = 1,
                        .pQueuePriorities = &queue_priority,
                    }
                );
                
            }
            else if(properties.queueFlags & VK_QUEUE_COMPUTE_BIT && _compute_index == -1)   {
                _compute_index = index;

                _queue_create_infos.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = static_cast<uint32_t>(index),
                        .queueCount = 1,
                        .pQueuePriorities = &queue_priority,
                    }
                );
            }
            else if(properties.queueFlags & VK_QUEUE_SPARSE_BINDING_BIT && _raytracing_index == -1)    {
                _raytracing_index = index;

                _queue_create_infos.push_back(
                    VkDeviceQueueCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .queueFamilyIndex = static_cast<uint32_t>(index),
                        .queueCount = 1,
                        .pQueuePriorities = &queue_priority,
                    }
                );

            }
            
            index++;

        }

        if(_queue_create_infos.size() == 0)
            throw std::runtime_error("Nie udalo sie uzyskac wystarczajacej ilosc VkDeviceQueueCreateInfo!");

    }

    void tecma_engine_device::create_device()   {
        VkDeviceCreateInfo _device_info{};
        VkPhysicalDeviceDescriptorIndexingFeatures _indexing_features{};

        _indexing_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES,
        _indexing_features.descriptorBindingUpdateUnusedWhilePending = VK_TRUE;
        _indexing_features.pNext = nullptr;

        _device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        _device_info.pNext = &_indexing_features;
        _device_info.flags = 0;

        if(!_validation_layers) {
            _device_info.ppEnabledLayerNames = nullptr;
            _device_info.enabledLayerCount = 0;

        }
        else if(_validation_layers && are_device_layers_supported())    {
            _device_info.ppEnabledLayerNames = _required_layers.data();
            _device_info.enabledLayerCount = static_cast<uint32_t>(_required_layers.size());
            
        }

        if(are_device_extensions_supported())   {
            _device_info.ppEnabledExtensionNames = _device_extensions.data();
            _device_info.enabledExtensionCount = static_cast<uint32_t>(_device_extensions.size());

        }

        _device_info.pEnabledFeatures = &_features;
        _device_info.pQueueCreateInfos = _queue_create_infos.data();
        _device_info.queueCreateInfoCount = static_cast<uint32_t>(_queue_create_infos.size());

        tecma_engine_status_messenger::vulkan_component_status(_device, vkCreateDevice(_physical_device, &_device_info, nullptr, &_device), VK_OBJECT_TYPE_DEVICE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);
    
        if(_graphics_index != -1)
            vkGetDeviceQueue(_device, _graphics_index, 0, &_graphics_queue);
        if(_compute_index != -1)
            vkGetDeviceQueue(_device, _compute_index, 0, &_compute_queue);
        if(_present_index != -1)
            vkGetDeviceQueue(_device, _present_index, 0, &_present_queue);
        if(_raytracing_index != -1)
            vkGetDeviceQueue(_device, _raytracing_index, 0, &_raytracing_queue);

    }

    void tecma_engine_device::create_command_pool() {
        VkCommandPoolCreateInfo command_pool_info{};

        command_pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        command_pool_info.pNext = nullptr;
        command_pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        command_pool_info.queueFamilyIndex = _graphics_index;

        tecma_engine_status_messenger::vulkan_component_status(_command_pool, vkCreateCommandPool(_device, &command_pool_info, nullptr, &_command_pool), VK_OBJECT_TYPE_COMMAND_POOL, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }

    bool tecma_engine_device::are_instance_extensions_supported() {
        uint32_t extension_count = 0;

        vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, nullptr);

        if(extension_count == 0)
            throw std::runtime_error("Nie udalo sie znalezc zadnych VkLayerProperties!");

        std::vector<VkExtensionProperties> properties(extension_count);

        vkEnumerateInstanceExtensionProperties(nullptr, &extension_count, properties.data());

        int supported_extensions = 0;

        for(auto& extension : properties)   {
            for(int i = 0; i < _instance_extensions.size(); i++)
                if(strcmp(extension.extensionName, _instance_extensions[i]) == 0)
                    supported_extensions++;

            std::cout << extension.extensionName << std::endl;

        }

        if(supported_extensions == _instance_extensions.size())
            return true;
        else
            throw std::runtime_error("Nie wszystkie VkExtensionProperties sa wspierane!");

        return false;

    }

    bool tecma_engine_device::are_instance_layers_supported() {
        uint32_t layer_count = 0;

        vkEnumerateInstanceLayerProperties(&layer_count, nullptr);

        if(layer_count == 0)
            throw std::runtime_error("Nie udalo sie znalezc zadnych VkLayerProperties!");

        std::vector<VkLayerProperties> properties(layer_count);

        vkEnumerateInstanceLayerProperties(&layer_count, properties.data());

        int supported_layers = 0;

        for(auto& layer : properties)   {
            for(int i = 0; i < _required_layers.size(); i++)
                if(strcmp(layer.layerName, _required_layers[i]) == 0)
                    supported_layers++;

            std::cout << supported_layers << " " << layer.layerName << std::endl;

        }

        if(supported_layers == _required_layers.size())
            return true;
        else
            throw std::runtime_error("Nie wszystkie VkLayerProperties sa wspierane!");

        return false;

    }

    bool tecma_engine_device::are_device_extensions_supported() {
        uint32_t extension_count = 0;

        vkEnumerateDeviceExtensionProperties(_physical_device, nullptr, &extension_count, nullptr);

        if(extension_count == 0)
            throw std::runtime_error("Nie udalo sie uzyskac zadnych VkExtensionProperties!");

        std::vector<VkExtensionProperties> extensions(extension_count);

        vkEnumerateDeviceExtensionProperties(_physical_device, nullptr, &extension_count, extensions.data());

        int supported_extensions = 0;

        for(auto& extension : extensions)   {
            for(int i = 0; i < _device_extensions.size(); i++)
                if(strcmp(extension.extensionName, _device_extensions[i]) == 0)
                    supported_extensions++;

            std::cout << supported_extensions << extension.extensionName << std::endl;

        }

        if(supported_extensions == _device_extensions.size())
            return true;
        else
            throw std::runtime_error("Nie wszystkie VkExtensionProperties sa wspierane!");

        return false;

    }

    bool tecma_engine_device::are_device_layers_supported() {
        uint32_t layer_count = 0;

        vkEnumerateDeviceLayerProperties(_physical_device, &layer_count, nullptr);

        if(layer_count == 0)
            throw std::runtime_error("Nie udalo sie uzyskac zadnych VkLayerProperties!");

        std::vector<VkLayerProperties> layers(layer_count);

        vkEnumerateDeviceLayerProperties(_physical_device, &layer_count, layers.data());

        int supported_layers = 0;

        for(auto& layer : layers)   {
            for(int i = 0; i < _required_layers.size(); i++)
                if(strcmp(layer.layerName, _required_layers[i]) == 0)
                    supported_layers++;

        }

        if(supported_layers == _required_layers.size())
            return true;
        else
            throw std::runtime_error("Nie wszystkie VkLayerProperties sa wspierane!");

        return false;

    }

    bool tecma_engine_device::is_surface_format_available(VkSurfaceFormatKHR &requested_format) {
        uint32_t format_count = 0;

        vkGetPhysicalDeviceSurfaceFormatsKHR(_physical_device, _surface, &format_count, nullptr);

        if(format_count == 0)
            throw std::runtime_error("Nie udalo sie znalezc zadnego VkSurfaceFormatKHR");

        std::vector<VkSurfaceFormatKHR> formats(format_count);

        vkGetPhysicalDeviceSurfaceFormatsKHR(_physical_device, _surface, &format_count, formats.data());

        for(auto& format : formats) {
            if(format.format == requested_format.format && format.colorSpace == requested_format.colorSpace)    {
                _format = format;
                return true;

            }

            std::cout << "\nsurface format: " << format.format << " " << format.colorSpace << std::endl;

        }

        return false;

    }

    bool tecma_engine_device::is_present_mode_available(VkPresentModeKHR &requested_present_mode)   {
        uint32_t present_mode_count = 0;

        vkGetPhysicalDeviceSurfacePresentModesKHR(_physical_device, _surface, &present_mode_count, nullptr);

        if(present_mode_count == 0)
            throw std::runtime_error("Nie udalo sie znalezc zadnego VkPresentModeKHR!");

        std::vector<VkPresentModeKHR> present_modes(present_mode_count);

        vkGetPhysicalDeviceSurfacePresentModesKHR(_physical_device, _surface, &present_mode_count, present_modes.data());

        for(auto& present_mode : present_modes) {
            if(present_mode == requested_present_mode)  {
                _present_mode = present_mode;
                return true;

            }

            std::cout << "\npresent mode: " << present_mode << std::endl;

        }

        return false;

    }

};

*/