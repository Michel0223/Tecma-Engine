#include "tecma_engine_device.hpp"

namespace TecmaEngine   {
    TecmaDevice::TecmaDevice(
        GLFWwindow* AppWindow,
        const VkApplicationInfo &AppInfo,
        TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
        const std::vector<const char*> &InstanceExtensions,
        const std::vector<const char*> &DeviceExtensions
    )  {
        AreInstanceExtensionsSupported(
            InstanceExtensions
        );
        CreateInstance(
            AppInfo,
            InstanceExtensions
        );
        PickPhysicalDevice(
            PhysicalDeviceInformations
        );
        AreDeviceExtensionsSupported(
            DeviceExtensions
        );
        CreateQueueCreateInfos();
        CreateSurface(
            AppWindow
        );
        CreateDevice(
            PhysicalDeviceInformations,
            DeviceExtensions
        );
        CreateCommandPools();

        std::cout << "Created TecmaDevice class with success." << std::endl;

    }

    const VkInstance &TecmaDevice::GetInstance() const { return Instance; }
    const VkSurfaceKHR &TecmaDevice::GetSurface() const { return Surface; }
    const VkPhysicalDevice &TecmaDevice::GetPhysicalDevice() const { return PhysicalDevice; }
    const TecmaVkQueueFamilyDependencies &TecmaDevice::GetQueueFamilies() const { return QueueFamilies; }
    const VkDevice &TecmaDevice::GetDevice() const { return Device; }
    const VkCommandPool &TecmaDevice::GetCommandPool(const uint32_t Index) const { return CommandPools[Index]; }

    void TecmaDevice::CleanUpTecmaDevice()   {
        vkDeviceWaitIdle(
            Device
        );

        for(auto& CommandPool : CommandPools)
            vkDestroyCommandPool(
                Device,
                CommandPool,
                nullptr
            );

        vkDestroyDevice(
            Device, 
            nullptr
        );
        
        vkDestroySurfaceKHR(
            Instance, 
            Surface, 
            nullptr
        );

        vkDestroyInstance(
            Instance,
            nullptr
        );

        std::cout << "Destroyed TecmaDevice class with success." << std::endl;

    }

    void TecmaDevice::CreateInstance(
        const VkApplicationInfo &AppInfo,
        const std::vector<const char*> &InstanceExtensions
    )  {
        VkInstanceCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.pApplicationInfo = &AppInfo;
        Info.enabledExtensionCount = static_cast<uint32_t>(InstanceExtensions.size());
        Info.ppEnabledExtensionNames = InstanceExtensions.data();

        if(AreValidationLayersEnabled)  {
            Info.enabledLayerCount = static_cast<uint32_t>(ValidationLayers.size());
            Info.ppEnabledLayerNames = ValidationLayers.data();
        }
        else{
            Info.enabledLayerCount = 0;
            Info.ppEnabledLayerNames = nullptr;    
        }

        if(
            vkCreateInstance(
                &Info,
                nullptr,
                &Instance
            ) 
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkInstance!");

    }

    void TecmaDevice::CreateSurface(
        GLFWwindow* AppWindow
    )   {
        #if defined(__WIN32) || defined(__WIN64)
        #elif defined(__linux__)
            VkXlibSurfaceCreateInfoKHR Info{};

            Info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
            Info.pNext = nullptr;
            Info.flags = 0;
            Info.dpy = glfwGetX11Display();
            Info.window = glfwGetX11Window(AppWindow);

            if(
                vkCreateXlibSurfaceKHR(
                    Instance,
                    &Info,
                    nullptr,
                    &Surface
                ) 
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkSurfaceKHR!");
        #endif

    }

    void TecmaDevice::PickPhysicalDevice(
        TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations
    )  {
        uint32_t Count = 0;

        if(
            vkEnumeratePhysicalDevices(
                Instance, 
                &Count, 
                nullptr
            ) 
                != 
                VK_SUCCESS ||
                Count == 0
        ) throw std::runtime_error("There are no physical devices!");

        std::vector<VkPhysicalDevice> PhysicalDevices(Count);

        if(
            vkEnumeratePhysicalDevices(
                Instance, 
                &Count, 
                PhysicalDevices.data()
            ) 
                != 
                VK_SUCCESS ||
                Count == 0
        ) throw std::runtime_error("There are no physical devices!");

        PhysicalDevice = PhysicalDevices[0];

        vkGetPhysicalDeviceFeatures(PhysicalDevice, &PhysicalDeviceInformations.PhysicalDeviceFeatures);
        vkGetPhysicalDeviceProperties(PhysicalDevice, &PhysicalDeviceInformations.PhysicalDeviceProperties);
        vkGetPhysicalDeviceMemoryProperties(PhysicalDevice, &PhysicalDeviceInformations.PhysicalDeviceMemoryProperties);

        if(PhysicalDeviceInformations.PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_OTHER) { std::cout << "Using VkPhysicalDevice : VK_PHYSICAL_DEVICE_TYPE_OTHER " << PhysicalDeviceInformations.PhysicalDeviceProperties.deviceName << std::endl; }
        else if(PhysicalDeviceInformations.PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) { std::cout << "Using VkPhysicalDevice : VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU " << PhysicalDeviceInformations.PhysicalDeviceProperties.deviceName << std::endl; }
        else if(PhysicalDeviceInformations.PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) { std::cout << "Using VkPhysicalDevice : VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU " << PhysicalDeviceInformations.PhysicalDeviceProperties.deviceName << std::endl; }
        else if(PhysicalDeviceInformations.PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU) { std::cout << "Using VkPhysicalDevice : VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU " << PhysicalDeviceInformations.PhysicalDeviceProperties.deviceName << std::endl; }
        else if(PhysicalDeviceInformations.PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU) { std::cout << "Using VkPhysicalDevice : VK_PHYSICAL_DEVICE_TYPE_CPU " << PhysicalDeviceInformations.PhysicalDeviceProperties.deviceName << std::endl; }

    }

    void TecmaDevice::CreateQueueCreateInfos()   {
        uint32_t Count = 0;

        vkGetPhysicalDeviceQueueFamilyProperties(
            PhysicalDevice,
            &Count,
            nullptr
        );

        if(
            Count == 0
        ) throw std::runtime_error("Failed to get VkQueueFamilyProperties!");

        std::vector<VkQueueFamilyProperties> Properties(Count);

        vkGetPhysicalDeviceQueueFamilyProperties(
            PhysicalDevice,
            &Count,
            Properties.data()
        );

        uint32_t Index = 0;

        QueueFamilies.QueuePriorities.resize(Properties.size());


        for(auto& Property : Properties)    {
            if(
                Property.queueFlags & TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES
            )   {
                QueueFamilies.Queues[TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES].resize(Property.queueCount);

            }
            else if(
                Property.queueFlags & TMA_ENGINE_COMPUTE_QUEUE_FAMILIES
            )   {
                QueueFamilies.Queues[TMA_ENGINE_COMPUTE_QUEUE_FAMILIES].resize(Property.queueCount);

            }
            else if(
                Property.queueFlags & TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES
            )   {
                QueueFamilies.Queues[TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES].resize(Property.queueCount);

            }
            else if(
                Property.queueFlags & TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES
            )   {
                QueueFamilies.Queues[TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES].resize(Property.queueCount);

            }
            else if(
                Property.queueFlags & TMA_ENGINE_TRANSFER_QUEUE_FAMILIES
            )   {
                QueueFamilies.Queues[TMA_ENGINE_TRANSFER_QUEUE_FAMILIES].resize(Property.queueCount);

            }

            for(int i = 0; i < Property.queueCount; i++)
                QueueFamilies.QueuePriorities[Index].push_back(1.0f);

            QueueFamilies.QueueFamiliesIndices.push_back(std::make_pair(Index, Property.queueFlags));
            QueueFamilies.QueueFamiliesCreateInfos.push_back(
                VkDeviceQueueCreateInfo{
                    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .queueFamilyIndex = Index,
                    .queueCount = Property.queueCount,
                    .pQueuePriorities = QueueFamilies.QueuePriorities[Index].data()
                }

            );

            Index++;

        }

    }

    void TecmaDevice::CreateDevice(
        const TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
        const std::vector<const char*> &DeviceExtensions
    ) {
        VkDeviceCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.enabledExtensionCount = static_cast<uint32_t>(DeviceExtensions.size());
        Info.ppEnabledExtensionNames = DeviceExtensions.data();
        Info.queueCreateInfoCount = static_cast<uint32_t>(QueueFamilies.QueueFamiliesCreateInfos.size());
        Info.pQueueCreateInfos = QueueFamilies.QueueFamiliesCreateInfos.data();
        Info.pEnabledFeatures = &PhysicalDeviceInformations.PhysicalDeviceFeatures;

        if(
            vkCreateDevice(
                PhysicalDevice,
                &Info,
                nullptr,
                &Device
            ) 
            != 
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkDevice!");

        for(uint32_t i = 0; i < QueueFamilies.Queues[TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES].size(); i++)
            vkGetDeviceQueue(
                Device,
                QueueFamilies.GetQueueFamilyIndex(TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES),
                i,
                &QueueFamilies.Queues[TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES][i]
            );

        std::cout << "Got graphics queues with success" << std::endl;

        for(uint32_t i = 0; i < QueueFamilies.Queues[TMA_ENGINE_COMPUTE_QUEUE_FAMILIES].size(); i++)
            vkGetDeviceQueue(
                Device,
                QueueFamilies.GetQueueFamilyIndex(TMA_ENGINE_COMPUTE_QUEUE_FAMILIES),
                i,
                &QueueFamilies.Queues[TMA_ENGINE_COMPUTE_QUEUE_FAMILIES][i]
            );

        std::cout << "Got compute queues with success" << std::endl;

        for(uint32_t i = 0; i < QueueFamilies.Queues[TMA_ENGINE_TRANSFER_QUEUE_FAMILIES].size(); i++)
            vkGetDeviceQueue(
                Device,
                QueueFamilies.GetQueueFamilyIndex(TMA_ENGINE_TRANSFER_QUEUE_FAMILIES),
                i,
                &QueueFamilies.Queues[TMA_ENGINE_TRANSFER_QUEUE_FAMILIES][i]
            );

        std::cout << "Got transfer queues with success" << std::endl;

        for(uint32_t i = 0; i < QueueFamilies.Queues[TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES].size(); i++)
            vkGetDeviceQueue(
                Device,
                QueueFamilies.GetQueueFamilyIndex(TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES),
                i,
                &QueueFamilies.Queues[TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES][i]
            );

        std::cout << "Got video decode queues with success" << std::endl;

        for(uint32_t i = 0; i < QueueFamilies.Queues[TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES].size(); i++)
            vkGetDeviceQueue(
                Device,
                QueueFamilies.GetQueueFamilyIndex(TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES),
                i,
                &QueueFamilies.Queues[TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES][i]
            );

        std::cout << "Got video encode queues with success" << std::endl;

    }

    void TecmaDevice::CreateCommandPools()   {
        VkCommandPoolCreateInfo Info{};

        CommandPools.resize(QueueFamilies.QueueFamiliesIndices.size());

        Info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;

        for(int i = 0; i < CommandPools.size(); i++)   {
            Info.queueFamilyIndex = QueueFamilies.QueueFamiliesIndices[i].first;

            if(
                vkCreateCommandPool(
                    Device,
                    &Info,
                    nullptr,
                    &CommandPools[i]
                )
                !=
                VK_SUCCESS
            )   throw std::runtime_error("Failed to create VkCommandPool!");

        }

    }

    void TecmaDevice::AreInstanceExtensionsSupported(
        const std::vector<const char*> &InstanceExtensions
    )   {
        uint32_t Count = 0;

        if(
            vkEnumerateInstanceExtensionProperties(
                nullptr, 
                &Count, 
                nullptr
            )
            !=
            VK_SUCCESS ||
            Count == 0
        ) throw std::runtime_error("No VkInstance extensions are present!");

        std::vector<VkExtensionProperties> Extensions(Count);

        if(
            vkEnumerateInstanceExtensionProperties(
                nullptr, 
                &Count, 
                Extensions.data()
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("No VkInstance extensions are present!");

        int Supported = 0;

        for(auto& Extension : Extensions)   {
            for(int i = 0; i < InstanceExtensions.size(); i++)
                if(strcmp(Extension.extensionName, InstanceExtensions[i]) == 0)
                    Supported++;
        }

        if(Supported != InstanceExtensions.size())
            throw std::runtime_error("Not all VkInstance extensions are supported!");

    }

    void TecmaDevice::AreDeviceExtensionsSupported(
        const std::vector<const char*> &DeviceExtensions
    )   {
        uint32_t Count = 0;

        if(
            vkEnumerateDeviceExtensionProperties(
                PhysicalDevice,
                nullptr,
                &Count,
                nullptr
            )
            !=
            VK_SUCCESS ||
            Count == 0
        ) throw std::runtime_error("No VkInstance extensions are present!");

        std::vector<VkExtensionProperties> Extensions(Count);

        if(
            vkEnumerateDeviceExtensionProperties(
                PhysicalDevice,
                nullptr,
                &Count,
                Extensions.data()
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("No VkInstance extensions are present!");

        uint32_t Supported = 0;

        for(auto& Extension : Extensions)   {
            for(int i = 0; i < DeviceExtensions.size(); i++)
                if(strcmp(Extension.extensionName, DeviceExtensions[i]) == 0)
                    Supported++;

        }

        if(Supported != DeviceExtensions.size())
            throw std::runtime_error("Not all VkDevice extensions are supported!");

    }

};