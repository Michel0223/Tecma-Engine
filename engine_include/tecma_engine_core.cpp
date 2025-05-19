#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    TecmaFileManager::TecmaFileManager()    {
        std::cout << "Created TecmaFileManager class with success" << std::endl;

    }

    void* const &TecmaFileManager::GetFileData(
        const std::string &FileName
    ) const  { 
        if(FileData.size() == 0)
            std::cout << "TecmaFileManager has no files yet!" << std::endl;
        else    {
            for(int i = 0; i < FileData.size(); i++)    {
                if(strcmp(FileData[i].second.c_str(), FileName.c_str()) == 0)
                    return FileData[i].first;

                std::cout << "TecmaFileManager couldn't find matching file." << std::endl;

                return nullptr;

            }

        }
        
    }

    const bool TecmaFileManager::DoesFileExist(
        const std::string &Path
    )   {
        if(fopen(Path.c_str(), "r"))
            return true;
        else    
            return false;

    }

    TecmaCore::TecmaCore(
        uint32_t AppMajorVersion,
        uint32_t AppMinorVersion,
        uint32_t AppPatchVersion,
        const std::string &AppName
    ) : TecmaApplicationVersion(VK_MAKE_VERSION(
        AppMajorVersion,
        AppMinorVersion,
        AppPatchVersion)),
        TecmaApplicationName(AppName)
    {
        #ifndef NDEBUG
            AreValidationLayersSupported();
        #endif

        AppInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        AppInfo.pNext = nullptr;
        AppInfo.apiVersion = TMA_ENGINE_USING_VK_VERSION;
        AppInfo.applicationVersion = TecmaApplicationVersion;
        AppInfo.pApplicationName = TecmaApplicationName.c_str();
        AppInfo.engineVersion = TMA_ENGINE_VERSION;
        AppInfo.pEngineName = TMA_ENGINE_NAME;

        std::cout << "Created TecmaCore class with success." << std::endl;

    }

    #ifndef NDEBUG
        PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessengerEXT = nullptr;
        PFN_vkCreateDebugReportCallbackEXT vkCreateDebugReportCallbackEXT = nullptr;
    #endif

    PFN_vkCreateRayTracingPipelinesKHR vkCreateRayTracingPipelinesKHR = nullptr;

    const VkApplicationInfo &TecmaCore::GetApplicationInfo() const { return AppInfo; }
    const uint32_t &TecmaCore::GetApplicationVersion() const { return TecmaApplicationVersion; }
    const std::string &TecmaCore::GetApplicationName() const { return TecmaApplicationName; }
    const std::vector<const char*> &TecmaCore::GetInstanceExtensions() const { return InstanceExtensions; }
    TecmaVkPhysicalDeviceInformations &TecmaCore::GetPhysicalDeviceInformations() { return PhysicalDeviceInformations; }
    const std::vector<const char*> &TecmaCore::GetDeviceExtensions() const { return DeviceExtensions; }
    const TecmaVkSwapchainSupport &TecmaCore::GetSwapchainSupport() const { return SwapchainSupport; }
    const TecmaGraphicsSettings &TecmaCore::GetGraphicsSettings() const { return GraphicsSettings; }

    #ifndef NDEBUG
        void TecmaCore::AreValidationLayersSupported()  {
            uint32_t Count = 0;

            if(
                vkEnumerateInstanceLayerProperties(&Count, nullptr) 
                !=
                VK_SUCCESS ||
                Count == 0
            ) throw std::runtime_error("There are no validation layers present!");

            std::vector<VkLayerProperties> LayersProperties(Count);

            if(
                vkEnumerateInstanceLayerProperties(&Count, LayersProperties.data()) 
                !=
                VK_SUCCESS ||
                Count == 0
            ) throw std::runtime_error("There are no validation layers present!");

            int Supported = 0;

            for(auto& Layer : LayersProperties)    {
                for(int i = 0; i < ValidationLayers.size(); i++)
                    if(strcmp(Layer.layerName, ValidationLayers[i]) == 0)
                        Supported++;

            }

            if(Supported != ValidationLayers.size())
                throw std::runtime_error("Not all validation layers are supported!");

        }
    #endif

    void TecmaCore::InitSwapchainSupport(
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface
    )   {
        InitPresentMode(
            PhysicalDevice,
            Surface
        );

        InitCapabilities(
            PhysicalDevice,
            Surface
        );

        InitRenderPassDependencies();

    }

    void TecmaCore::InitVulkanDependencies(
        const VkInstance& Instance,
        const VkDevice& Device
    )   {
    #ifndef NDEBUG
        vkCreateDebugUtilsMessengerEXT = 
        (PFN_vkCreateDebugUtilsMessengerEXT) 
        vkGetInstanceProcAddr(Instance, "vkCreateDebugUtilsMessengerEXT");

        vkCreateDebugReportCallbackEXT = 
        (PFN_vkCreateDebugReportCallbackEXT) 
        vkGetInstanceProcAddr(Instance, "vkCreateDebugReportCallbackEXT");
    #endif

        vkCreateRayTracingPipelinesKHR = 
        (PFN_vkCreateRayTracingPipelinesKHR) 
        vkGetDeviceProcAddr(Device, "vkCreateRayTracingPipelinesKHR");

    }

    uint32_t FindMemoryTypeIndex(
        const VkPhysicalDevice &PhysicalDevice,
        const uint32_t TypeFilter,          
        const VkMemoryPropertyFlags Properties,
        const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties
    ) {
        for (uint32_t i = 0; i < PhysicalDeviceMemoryProperties.memoryTypeCount; i++) {
            if(
                (
                    TypeFilter & (1 << i)
                ) 
                != 
                0 && 
                (
                    PhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & 
                    Properties
                ) 
                == 
                Properties
            ) {
                return i;
            }
        }
    
        throw std::runtime_error("Failed to find suitable memory type!");
    }

    void TecmaCore::InitPresentMode(
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface
    ) {
        uint32_t Count = 0;

        if(
            vkGetPhysicalDeviceSurfacePresentModesKHR(
                PhysicalDevice,
                Surface,
                &Count,
                nullptr
            )
            != VK_SUCCESS ||
            Count == 0
        ) throw std::runtime_error("Failed to get VkPresentModeKHR's!");

        std::vector<VkPresentModeKHR> PresentModes(Count);

        if(
            vkGetPhysicalDeviceSurfacePresentModesKHR(
                PhysicalDevice,
                Surface,
                &Count,
                PresentModes.data()
            )
            != VK_SUCCESS ||
            Count == 0
        ) throw std::runtime_error("Failed to get VkPresentModeKHR's!");

        std::vector<VkPresentModeKHR> BestToWorst = {
            VK_PRESENT_MODE_MAILBOX_KHR,
            VK_PRESENT_MODE_FIFO_KHR,
            VK_PRESENT_MODE_FIFO_RELAXED_KHR,
            VK_PRESENT_MODE_IMMEDIATE_KHR
        };

        for(int i = 0; i < BestToWorst.size(); i++) {
            for(auto& mode : PresentModes)
                if(mode == BestToWorst[i])  {
                    std::cout << "Using VkPresentModeKHR : ";

                    if(mode == VK_PRESENT_MODE_MAILBOX_KHR) std::cout << "VK_PRESENT_MODE_MAILBOX_KHR" << std::endl;
                    else if(mode == VK_PRESENT_MODE_FIFO_KHR) std::cout << "VK_PRESENT_MODE_FIFO_KHR" << std::endl;
                    else if(mode == VK_PRESENT_MODE_FIFO_RELAXED_KHR) std::cout << "VK_PRESENT_MODE_FIFO_RELAXED_KHR" << std::endl;
                    else if(mode == VK_PRESENT_MODE_IMMEDIATE_KHR) std::cout << "VK_PRESENT_MODE_IMMEDIATE_KHR" << std::endl;

                    SwapchainSupport.PresentMode = mode;

                    return;

                }

        }

        throw std::runtime_error("No VkPresentModeKHR has been returned critical error!");

    }
    
    void TecmaCore::InitCapabilities(
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface
    ) {
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(PhysicalDevice, Surface, &SwapchainSupport.Capabilities);

        SwapchainSupport.Capabilities.currentExtent.width = TMA_ENGINE_MIN_WINDOW_WIDTH;
        SwapchainSupport.Capabilities.currentExtent.height = TMA_ENGINE_MIN_WINDOW_HEIGHT;

    }

    void TecmaCore::InitRenderPassDependencies()    {
        SwapchainSupport.RenderPassAttachmentsDescriptions = {
            VkAttachmentDescription{
                0,
                TMA_ENGINE_USING_VK_FORMAT,
                GraphicsSettings.TecmaMsaa,
                VK_ATTACHMENT_LOAD_OP_CLEAR,
                VK_ATTACHMENT_STORE_OP_STORE,
                VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                VK_ATTACHMENT_STORE_OP_DONT_CARE,
                VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
            },
            VkAttachmentDescription{
                0,
                TMA_ENGINE_USING_VK_DEPTH_FORMAT,
                GraphicsSettings.TecmaMsaa,
                VK_ATTACHMENT_LOAD_OP_CLEAR,
                VK_ATTACHMENT_STORE_OP_STORE,
                VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                VK_ATTACHMENT_STORE_OP_DONT_CARE,
                VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
            }

        };

        SwapchainSupport.RenderPassSubpassDependencies = {
            VkSubpassDependency{
                VK_SUBPASS_EXTERNAL, 
                0,
                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT, 
                0,
                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                0

            },
            VkSubpassDependency{
                0,
                VK_SUBPASS_EXTERNAL,
                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                VK_PIPELINE_STAGE_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
                VK_ACCESS_INPUT_ATTACHMENT_READ_BIT,
                0

            }

        };

        ColorReference.attachment = 0;
        ColorReference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        DepthReference.attachment = 1;
        DepthReference.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        if(GraphicsSettings.TecmaMsaa == VK_SAMPLE_COUNT_1_BIT) {
            SwapchainSupport.RenderPassSubpassDescriptions = {
                VkSubpassDescription{
                    0,
                    VK_PIPELINE_BIND_POINT_GRAPHICS,
                    0,
                    nullptr,
                    1,
                    &ColorReference,
                    nullptr,
                    &DepthReference,
                    0,
                    nullptr
                    
                }
    
            };
            
        }
        else {
            ResolveReference.attachment = 0;
            ResolveReference.layout = VK_IMAGE_LAYOUT_GENERAL;

            SwapchainSupport.RenderPassSubpassDescriptions = {
                VkSubpassDescription{
                    0,
                    VK_PIPELINE_BIND_POINT_GRAPHICS,
                    0,
                    nullptr,
                    1,
                    &ColorReference,
                    &ResolveReference,
                    &DepthReference,
                    0,
                    nullptr
                    
                }
    
            };

        }

    }

    void TecmaVkPipelineSupport::AddPushConstantsRange(
        uint32_t Offset,
        uint32_t Size,
        VkShaderStageFlags Stages
    )   {
        if(Offset < 0)
            throw std::runtime_error("Failed to add PushConstantsRange, offset is less than zero!");
        else if(Size <= 0)
            throw std::runtime_error("Failed to add PushConstantsRange, Size is less than zero or has value of zero!");
        else if(Offset + Size >= DeviceProperties.limits.maxPushConstantsSize)
            throw std::runtime_error("Failed to add PushConstantsRange, sum of offset and size is greater than device limit!");
        else
            PushConstantsRanges.push_back(
                VkPushConstantRange{
                    .stageFlags = Stages,
                    .offset = Offset,
                    .size = Size
                }
            );

    }

    void TecmaVkPipelineSupport::CreateDescriptorSetsPool(
        const VkDevice &Device
    ) {
        VkDescriptorPoolCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;

        if(
            vkCreateDescriptorPool(
                Device,
                &Info,
                nullptr,
                &DescriptorPool
            )
        ) throw std::runtime_error("Failed to create VkDescriptorPool!");

    }

    void TecmaVkPipelineSupport::CreateDescriptorSetsLayouts(
        const VkDevice &Device
    ) {

    }

    void TecmaVkPipelineSupport::AllocateDescriptorSets(
        const VkDevice &Device
    ) {

    }

    const std::vector<VkDynamicState> TecmaVkPipelineSupport::GetDynamicStates()    {
        return {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR
        };

    }

    const VkPipelineColorBlendAttachmentState TecmaVkPipelineSupport::InitVkPipelineColorBlendAttachments()  {
        return VkPipelineColorBlendAttachmentState{
            
        };

    }

    void TecmaVkPipelineSupport::InitPipelineColorBlendState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineColorBlendState = VkPipelineColorBlendStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_COLOR_WRITE_CREATE_INFO_EXT,
            nullptr,
            0,
            GraphicsSettings.LogicOpEnaled,
            GraphicsSettings.LogicOp,
            sizeof(GraphicsSettings.PipelineColorBlendAttachment) / sizeof(VkPipelineColorBlendAttachmentState),
            &GraphicsSettings.PipelineColorBlendAttachment,
            *GraphicsSettings.BlendConstants
        };
    }

    void TecmaVkPipelineSupport::InitPipelineDepthStencilState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineDepthStencilState = VkPipelineDepthStencilStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.DepthTestEnable,
            GraphicsSettings.DepthWriteEnable
        };

    }

    void TecmaVkPipelineSupport::GetPipelineInputAssemblyState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineInputAssemblyState = VkPipelineInputAssemblyStateCreateInfo{

        };

    }

    void TecmaVkPipelineSupport::GetPipelineMultisampleState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineMultisampleState = VkPipelineMultisampleStateCreateInfo{

        };

    }

    void TecmaVkPipelineSupport::GetPipelineRasterizationState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineRasterizationState = VkPipelineRasterizationStateCreateInfo{

        };

    }

    void TecmaVkPipelineSupport::GetPipelineTessellationState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineTessellationState = VkPipelineTessellationStateCreateInfo{

        };

    }

    void TecmaVkPipelineSupport::GetPipelineVertexInputState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineVertexInputState = VkPipelineVertexInputStateCreateInfo{

        };

    }

    void TecmaVkPipelineSupport::GetPipelineViewportState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineViewportState = VkPipelineViewportStateCreateInfo{

        };

    }


    TecmaVkPipelineSupport::TecmaVkPipelineSupport(
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkRenderPass &RenderPass,
        const VkPhysicalDeviceProperties &PhysicalDeviceProperties,
        const TecmaVkPipelineTypeFlags PipelineTypeFlag,
        const std::string &PipelineShaderFilesPath
    )   :
        DeviceProperties(PhysicalDeviceProperties)
    {
        if(PipelineTypeFlag == TecmaVkGraphicsPipeline) {
            PipelineStructureType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
            PipelinePointerNext = nullptr;
            PipelineFlags = 0;
            PipelineBaseIndex = -1;
            PipelineHandle = nullptr;

            PipelineDynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
            PipelineDynamicState.pNext = nullptr;
            PipelineDynamicState.flags = 0;
            PipelineDynamicState.dynamicStateCount = static_cast<uint32_t>(GetDynamicStates().size());
            PipelineDynamicState.pDynamicStates = GetDynamicStates().data();

            AddPushConstantsRange(
                0, 
                sizeof(TecmaCameraUniformBuffer), 
                VK_SHADER_STAGE_VERTEX_BIT
            );

            PipelineRenderPass = std::cref(RenderPass);
            PipelineSubpass = 0;
            InitPipelineColorBlendState(
                GraphicsSettings
            );
            /*PipelineDepthStencilState = InitPipelineDepthStencilState(
                GraphicsSettings
            );
            PipelineInputAssemblyState = InitPipelineInputAssemblyState(
                GraphicsSettings
            );
            PipelineMultisampleState = InitPipelineMultisampleState(
                GraphicsSettings
            );
            PipelineRasterizationState = InitPipelineRasterizationState(
                GraphicsSettings
            );
            PipelineTessellationState = InitPipelineTessellationState(
                GraphicsSettings
            );
            PipelineVertexInputState = InitPipelineVertexInputState(
                GraphicsSettings
            );
            PipelineViewportState = InitPipelineViewportState(
                GraphicsSettings
            );*/
            
            DescriptorSetsLayouts;               
            ShaderModules;             

        }
        else if(PipelineTypeFlag == TecmaVkComputePipeline)    {
            PipelineStructureType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
            PipelinePointerNext = nullptr;
            PipelineFlags = 0;
            PipelineBaseIndex = -1;
            PipelineHandle = nullptr;

        }
        else if(PipelineTypeFlag == TecmaVkRayTracingPipeline)    {

        }
        else
            throw std::runtime_error("Unknown type of VkPipeline has been provided!");

    }

    const uint32_t                                          &TecmaVkQueueFamilyDependencies::GetQueueFamilyIndex(
        const VkQueueFlags &QueueFlag
    ) const {
        for(auto& Index : QueueFamiliesIndices)
            if(Index.second & QueueFlag)
                return Index.first;
            
        throw std::runtime_error("Failed to return queue family index, wrong VkQueueFlags input!");

    }

    std::vector<uint32_t>                                   TecmaVkQueueFamilyDependencies::GetQueueFamilyIndices() const {
        std::vector<uint32_t> result;
        result.reserve(QueueFamiliesIndices.size()); 

        std::transform(
            QueueFamiliesIndices.begin(), 
            QueueFamiliesIndices.end(), 
            std::back_inserter(result),
            [](const std::pair<uint32_t, VkQueueFlags>& Index) { return Index.first; }
        );

        return result;

    }

    // global getters
        
    const VkStructureType                                   &TecmaVkPipelineSupport::GetPipelineStructureType() const { return PipelineStructureType; }
    const void*                                             TecmaVkPipelineSupport::GetPipelinePointerNext() const { return PipelinePointerNext; }
    const VkPipelineCreateFlags                             &TecmaVkPipelineSupport::GetPipelineFlags() const { return PipelineFlags; }
    const int32_t                                           &TecmaVkPipelineSupport::GetPipelineBaseIndex() const { return PipelineBaseIndex; }
    const VkPipeline                                        &TecmaVkPipelineSupport::GetPipelineHandle() const { return PipelineHandle; }
    const std::vector<VkPushConstantRange>                  &TecmaVkPipelineSupport::GetPushConstantsRanges() const { return PushConstantsRanges; }                   
    const std::vector<VkDescriptorSetLayout>                &TecmaVkPipelineSupport::GetDescriptorSetsLayouts() const { return DescriptorSetsLayouts; }               
    const std::vector<VkPipelineShaderStageCreateInfo>      &TecmaVkPipelineSupport::GetShaderModules() const { return ShaderModules; }             
    const VkPipelineDynamicStateCreateInfo                  &TecmaVkPipelineSupport::GetPipelineDynamicState() const { return PipelineDynamicState; }
    
    // raytracing getters

    const uint32_t                                          &TecmaVkPipelineSupport::GetRaytracingPipelineRayBounces() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineRayBounces.value(); else throw std::runtime_error("RaytracingPipelineRayBounces has no value!"); }                                      
    const std::vector<VkRayTracingShaderGroupCreateInfoKHR> &TecmaVkPipelineSupport::GetRaytracingPipelineGroups() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineGroups.value(); else throw std::runtime_error("RaytracingPipelineGroups has no value!"); } 
    const VkPipelineLibraryCreateInfoKHR                    &TecmaVkPipelineSupport::GetRaytracingPipelineLibrary() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineLibrary.value(); else throw std::runtime_error("RaytracingPipelineLibrary has no value!"); }
    const VkRayTracingPipelineInterfaceCreateInfoKHR        &TecmaVkPipelineSupport::GetRaytracingPipelineInterface() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineInterface.value(); else throw std::runtime_error("RaytracingPipelineInterface has no value!"); }
    const VkDeferredOperationKHR                            &TecmaVkPipelineSupport::GetRaytracingPipelineDeferredOperation() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineDeferredOperation.value(); else throw std::runtime_error("RaytracingPipelineDeferredOperation has no value!"); }

    // graphics getters

    const VkRenderPass                                      &TecmaVkPipelineSupport::GetPipelineRenderPass() const { if(PipelineRenderPass.has_value()) return PipelineRenderPass.value().get(); else throw std::runtime_error("PipelineRenderPass has no value!"); }
    const uint32_t                                          &TecmaVkPipelineSupport::GetPipelineSubpass() const { if(PipelineSubpass.has_value()) return PipelineSubpass.value(); else throw std::runtime_error("PipelineSubpass has no value!"); }
    const VkPipelineColorBlendStateCreateInfo               &TecmaVkPipelineSupport::GetPipelineColorBlendState() const { if(PipelineColorBlendState.has_value()) return PipelineColorBlendState.value(); else throw std::runtime_error("PipelineColorBlendState has no value!"); }
    const VkPipelineDepthStencilStateCreateInfo             &TecmaVkPipelineSupport::GetPipelineDepthStencilState() const { if(PipelineDepthStencilState.has_value()) return PipelineDepthStencilState.value(); else throw std::runtime_error("PipelineDepthStencilState has no value!"); }
    const VkPipelineInputAssemblyStateCreateInfo            &TecmaVkPipelineSupport::GetPipelineInputAssemblyState() const { if(PipelineInputAssemblyState.has_value()) return PipelineInputAssemblyState.value(); else throw std::runtime_error("PipelineInputAssemblyState has no value!"); }
    const VkPipelineMultisampleStateCreateInfo              &TecmaVkPipelineSupport::GetPipelineMultisampleState() const { if(PipelineMultisampleState.has_value()) return PipelineMultisampleState.value(); else throw std::runtime_error("PipelineMultisampleState has no value!"); }
    const VkPipelineRasterizationStateCreateInfo            &TecmaVkPipelineSupport::GetPipelineRasterizationState() const { if(PipelineRasterizationState.has_value()) return PipelineRasterizationState.value(); else throw std::runtime_error("PipelineRasterizationState has no value!"); }
    const VkPipelineTessellationStateCreateInfo             &TecmaVkPipelineSupport::GetPipelineTessellationState() const { if(PipelineTessellationState.has_value()) return PipelineTessellationState.value(); else throw std::runtime_error("PipelineTessellationState has no value!"); }
    const VkPipelineVertexInputStateCreateInfo              &TecmaVkPipelineSupport::GetPipelineVertexInputState() const { if(PipelineVertexInputState.has_value()) return PipelineVertexInputState.value(); else throw std::runtime_error("PipelineVertexInputState has no value!"); }
    const VkPipelineViewportStateCreateInfo                 &TecmaVkPipelineSupport::GetPipelineViewportState() const { if(PipelineViewportState.has_value()) return PipelineViewportState.value(); else throw std::runtime_error("PipelineViewportState has no value!"); } 

};