#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    TecmaCore::TecmaCore(
        uint32_t AppMajorVersion,
        uint32_t AppMinorVersion,
        uint32_t AppPatchVersion,
        const std::string &AppName
    ) : TecmaApplicationVersion(
            VK_MAKE_VERSION(
                AppMajorVersion,
                AppMinorVersion,
                AppPatchVersion
            )
        ),
        TecmaApplicationName(
            InitAppName(
                AppName,
                AppMajorVersion,
                AppMinorVersion,
                AppPatchVersion
            )
        )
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
    TecmaVkSwapchainSupport &TecmaCore::GetSwapchainSupport() { return SwapchainSupport; }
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

    float Convexity2D(
        glm::vec2 V1,
        glm::vec2 V2
    )   {
        return V1.x * V2.y - V1.y * V2.x;

    }

    bool IsPoint2DInTriangle2D(
        glm::vec2 Suspect,
        std::tuple<glm::vec2, glm::vec2, glm::vec2> Triangle
    )   {
        float W1 = Convexity2D(std::get<1>(Triangle) - std::get<0>(Triangle), Suspect - std::get<0>(Triangle));
        float W2 = Convexity2D(std::get<2>(Triangle) - std::get<1>(Triangle), Suspect - std::get<1>(Triangle));
        float W3 = Convexity2D(std::get<0>(Triangle) - std::get<2>(Triangle), Suspect - std::get<2>(Triangle));

        return (W1 >= 0 && W2 >= 0 && W3 >= 0) || (W1 <= 0 && W2 <= 0 && W3 <= 0);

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

    void TecmaVkSwapchainSupport::UpdateCapabilities(
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface
    )   {
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(PhysicalDevice, Surface, &Capabilities);

    }
    
    void TecmaCore::InitCapabilities(
        const VkPhysicalDevice &PhysicalDevice,
        const VkSurfaceKHR &Surface
    ) {
        SwapchainSupport.UpdateCapabilities(PhysicalDevice, Surface);

        SwapchainSupport.Capabilities.currentExtent.width = TMA_ENGINE_MIN_WINDOW_WIDTH;
        SwapchainSupport.Capabilities.currentExtent.height = TMA_ENGINE_MIN_WINDOW_HEIGHT;

    }

    void TecmaCore::InitRenderPassDependencies()    {
        SwapchainSupport.RenderPassAttachmentsDescriptions = {
            VkAttachmentDescription{
                0,
                TMA_ENGINE_USING_VK_FORMAT,
                GraphicsSettings.TecmaSample,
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
                GraphicsSettings.TecmaSample,
                VK_ATTACHMENT_LOAD_OP_CLEAR,
                VK_ATTACHMENT_STORE_OP_DONT_CARE,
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

        if(GraphicsSettings.TecmaSample == VK_SAMPLE_COUNT_1_BIT) {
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

    const std::string TecmaCore::InitAppName(
        const std::string &AppName,
        const uint32_t &AppMajorVersion,
        const uint32_t &AppMinorVersion,
        const uint32_t &AppPatchVersion
    )   {
        return 
            AppName + " " +
            static_cast<char>(AppMajorVersion) + "." +
            static_cast<char>(AppMinorVersion) + "." +
            static_cast<char>(AppPatchVersion);

    }

    TecmaGraphicsSettings::TecmaGraphicsSettings()  {
        InitTecmaPipelineColorBlendAttachment();
        
        TecmaInputBindings = TecmaVertex::InitTecmaInputBindings();
        TecmaInputAttributes = TecmaVertex::InitTecmaInputAttributes();

        TecmaLogicOpEnaled = VK_FALSE;
        TecmaLogicOp = VK_LOGIC_OP_NO_OP;
        TecmaBlendConstants[0] = 0.0f;
        TecmaBlendConstants[1] = 0.0f;
        TecmaBlendConstants[2] = 0.0f;
        TecmaBlendConstants[3] = 0.0f;
        
        TecmaCompareOp = VK_COMPARE_OP_LESS;
        TecmaDepthTestEnable = VK_TRUE;
        TecmaDepthWriteEnable = VK_TRUE;

        TecmaDepthBoundsTestEnable = VK_FALSE;
        TecmaStencilTestEnable = VK_FALSE;

        // TecmaFront;
        // TecmaBack;
        // TecmaMinDepthBounds = 0.0f;
        // TecmaMaxDepthBounds = 1.0f;

        TecmaTopology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        TecmaPrimitiveRestart = VK_FALSE;

        TecmaSample = VK_SAMPLE_COUNT_1_BIT;
        TecmaSampleShadingEnable = VK_FALSE;
        TecmaMinSampleShading = 0.1f;
        TecmaSampleMask = 1;
        TecmaAlphaToCoverageEnable = VK_FALSE;
        TecmaAlphaToOneEnable = VK_FALSE;

        TecmaDepthClampEnable = VK_FALSE;
        TecmaRasterizerDiscardEnable = VK_FALSE;
        TecmaPolygonMode = VK_POLYGON_MODE_FILL;
        TecmaCullMode = VK_CULL_MODE_NONE;
        TecmaFrontFace =  VK_FRONT_FACE_CLOCKWISE;
        TecmaDepthBiasEnable = VK_FALSE;
        TecmaDepthBiasConstantFactor = 0.0001f;
        TecmaDepthBiasClamp = 1.0f;
        TecmaDepthBiasSlopeFactor = 0.0f;
        TecmaLineWidth = 2.0f;

        TecmaPatchControlPoints = 3;

    }

    void TecmaGraphicsSettings::InitTecmaPipelineColorBlendAttachment() {
        TecmaPipelineColorBlendAttachment.blendEnable = VK_FALSE;
        TecmaPipelineColorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;   
        TecmaPipelineColorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;  
        TecmaPipelineColorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;              
        TecmaPipelineColorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;   
        TecmaPipelineColorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;  
        TecmaPipelineColorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;              
        TecmaPipelineColorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT |
            VK_COLOR_COMPONENT_G_BIT |
            VK_COLOR_COMPONENT_B_BIT |
            VK_COLOR_COMPONENT_A_BIT;

    }

    void TecmaCameraUniformBuffer::UpdateCameraModelMatrix()    {
        TecmaCameraModelMatrix = glm::mat4(1.0f);
        TecmaCameraModelMatrix = glm::scale(
                                        TecmaCameraModelMatrix,
                                        {1.0f, 1.0f, 1.0f}
                                    );
        TecmaCameraModelMatrix = glm::rotate(
                                        TecmaCameraModelMatrix, 
                                        glm::radians(0.0f),
                                        {0.0f, 1.0f, 0.0f}
                                    );
        TecmaCameraModelMatrix = glm::translate(
                                        TecmaCameraModelMatrix, 
                                        {0.0f, 0.0f, 0.0f}
                                    );

    }

    void TecmaCameraUniformBuffer::UpdateCameraViewMatrix(
        const glm::vec3 &CameraPosition,
        const glm::vec3 &CameraRotation
    )   {
        const glm::vec3 CameraForward = glm::normalize(glm::vec3{
            glm::cos(glm::radians(CameraRotation.x)) * glm::cos(glm::radians(CameraRotation.y)),
            glm::sin(glm::radians(CameraRotation.x)),
            glm::sin(glm::radians(CameraRotation.y)) * glm::cos(glm::radians(CameraRotation.x))
        });
        const glm::vec3 CameraTarget = CameraPosition + CameraForward;

        TecmaCameraViewMatrix = glm::lookAt(
            CameraPosition,
            CameraTarget,
            TMA_ENGINE_WORLD_UP
        );

    }

    void TecmaCameraUniformBuffer::UpdateCameraProjectionMatrix(
        const float &CameraNear,
        const float &CameraFar,
        const float &CameraAspectRatio,
        const float &CameraFovY
    )   {
        TecmaCameraProjectionMatrix = glm::perspective(
            glm::radians(CameraFovY),
            CameraAspectRatio,
            CameraNear,
            CameraFar
        );

        TecmaCameraProjectionMatrix[1][1] *= -1;

    }

    TecmaCameraControls::TecmaCameraControls()  {
        MoveForward = GLFW_KEY_W;
        MoveLeft = GLFW_KEY_A;
        MoveRight = GLFW_KEY_D;
        MoveBackward = GLFW_KEY_S;
        MoveUp = GLFW_KEY_SPACE;
        MoveDown = GLFW_KEY_LEFT_SHIFT;
        RotateUp = GLFW_KEY_UP;
        RotateLeft = GLFW_KEY_LEFT;
        RotateRight = GLFW_KEY_RIGHT;
        RotateDown = GLFW_KEY_DOWN;
        RollLeft = GLFW_KEY_J;
        RollRight = GLFW_KEY_K;

    }

    const int &TecmaCameraControls::GetMoveForward() const { return MoveForward; }
    const int &TecmaCameraControls::GetMoveLeft() const { return MoveLeft; }
    const int &TecmaCameraControls::GetMoveRight() const { return MoveRight; }
    const int &TecmaCameraControls::GetMoveBackward() const { return MoveBackward; }
    const int &TecmaCameraControls::GetMoveUp() const { return MoveUp; }
    const int &TecmaCameraControls::GetMoveDown() const { return MoveDown; }
    const int &TecmaCameraControls::GetRotateUp() const { return RotateUp; }
    const int &TecmaCameraControls::GetRotateLeft() const { return RotateLeft; }
    const int &TecmaCameraControls::GetRotateRight() const { return RotateRight; }
    const int &TecmaCameraControls::GetRotateDown() const { return RotateDown; }
    const int &TecmaCameraControls::GetRollLeft() const { return RollLeft; }
    const int &TecmaCameraControls::GetRollRight() const { return RollRight; }

    const std::vector<VkVertexInputBindingDescription> TecmaVertex::InitTecmaInputBindings() {
        return {
            VkVertexInputBindingDescription{
                0,
                sizeof(TecmaVertex),
                VK_VERTEX_INPUT_RATE_VERTEX
            }
        };

    }   

    const std::vector<VkVertexInputAttributeDescription> TecmaVertex::InitTecmaInputAttributes() {
        return {
            VkVertexInputAttributeDescription{
                0,
                0,
                VK_FORMAT_R32G32B32_SFLOAT,
                offsetof(TecmaVertex, TecmaVertexPosition)  
            },
            VkVertexInputAttributeDescription{
                1,
                0,
                VK_FORMAT_R32G32B32_SFLOAT,
                offsetof(TecmaVertex, TecmaVertexNormal)  
              },
              VkVertexInputAttributeDescription{
                2,
                0,
                VK_FORMAT_R32G32_SFLOAT,
                offsetof(TecmaVertex, TecmaVertexTextureUv)  
              },

        };

    }

    void TecmaVkPipelineSupport::CleanVkPipelineSupportStruct(
        const VkDevice &Device
    ) {
        vkDeviceWaitIdle(
            Device
        );

        vkFreeDescriptorSets(
            Device,
            DescriptorPool,
            DescriptorSets.size(),
            DescriptorSets.data()
        );

        for(auto& DescriptorSetLayout : DescriptorSetsLayouts)
            vkDestroyDescriptorSetLayout(
                Device,
                DescriptorSetLayout,
                nullptr
            );

        vkDestroyDescriptorPool(
            Device,
            DescriptorPool,
            nullptr
        );
    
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

    void TecmaVkPipelineSupport::WriteImageToDescriptorSets(
        const VkCommandBuffer &Commandbuffer,
        const VkImage &Image,
        const VkDevice &Device,
        const VkImageView &ImageView,
        const VkImageLayout &ImageLayout,
        const VkSampler &Sampler
    )  {
        VkDescriptorImageInfo Info{};

        Info.imageLayout = ImageLayout;
        Info.sampler = Sampler,
        Info.imageView = ImageView;

        VkWriteDescriptorSet Write{};

        Write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        Write.dstBinding = 1;
        Write.dstArrayElement = 0;
        Write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        Write.descriptorCount = 1;
        Write.pImageInfo = &Info;

        for(auto& DescriptorSet : DescriptorSets)   {
            Write.dstSet = DescriptorSet;
            
            vkUpdateDescriptorSets(
                Device,
                1,
                &Write,
                0,
                nullptr
            );  

        }

    }

    void TecmaVkPipelineSupport::CreateDescriptorSetsPool(
        const VkDevice &Device
    ) {
        VkDescriptorPoolCreateInfo Info{};
        VkDescriptorPoolSize PoolSizes[] = {
            { 
                VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 
                TMA_ENGINE_MAX_FRAMES_IN_FLIGHT * TMA_ENGINE_MAX_FRAMES_IN_FLIGHT 
            },
            { 
                VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 
                TMA_ENGINE_MAX_FRAMES_IN_FLIGHT * TMA_ENGINE_MAX_FRAMES_IN_FLIGHT
            }
        };

        Info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        Info.maxSets = 100;
        Info.poolSizeCount = static_cast<uint32_t>(std::size(PoolSizes));
        Info.pPoolSizes = PoolSizes;

        if(
            vkCreateDescriptorPool(
                Device,
                &Info,
                nullptr,
                &DescriptorPool
            )
        ) throw std::runtime_error("Failed to create VkDescriptorPool!");

    }

    void TecmaVkPipelineSupport::InitBindings() {
        Bindings = {
            VkDescriptorSetLayoutBinding{
                0,
                VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                TMA_ENGINE_MAX_FRAMES_IN_FLIGHT,
                VK_SHADER_STAGE_VERTEX_BIT,
                nullptr
            },
            VkDescriptorSetLayoutBinding{
                1,
                VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                1,
                VK_SHADER_STAGE_FRAGMENT_BIT,
                nullptr
            }
            
        };

    }

    void TecmaVkPipelineSupport::CreateDescriptorSetsLayouts(
        const VkDevice &Device
    ) {
        DescriptorSetsLayouts.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);

        InitBindings();

        VkDescriptorSetLayoutCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.bindingCount = static_cast<uint32_t>(Bindings.size());
        Info.pBindings = Bindings.data();

        for(auto& DescriptorSetLayout : DescriptorSetsLayouts)  
            if(
                vkCreateDescriptorSetLayout(
                    Device,
                    &Info,
                    nullptr,
                    &DescriptorSetLayout
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkDescriptorSetLayout!");

    }

    void TecmaVkPipelineSupport::AllocateDescriptorSets(
        const VkDevice &Device
    ) {
        DescriptorSets.resize(TMA_ENGINE_MAX_FRAMES_IN_FLIGHT);

        VkDescriptorSetAllocateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        Info.pNext = nullptr;
        Info.descriptorPool = DescriptorPool;
        Info.descriptorSetCount = static_cast<uint32_t>(DescriptorSets.size());
        Info.pSetLayouts = DescriptorSetsLayouts.data();

        if(vkAllocateDescriptorSets(
                Device,
                &Info,
                DescriptorSets.data()
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to allocate VkDescriptorSet!");

    }

    const std::vector<VkDynamicState> TecmaVkPipelineSupport::GetDynamicStates()    {
        return {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR
        };

    }

    void TecmaVkPipelineSupport::InitPipelineColorBlendState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) { 
        PipelineColorBlendState = VkPipelineColorBlendStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.TecmaLogicOpEnaled,
            GraphicsSettings.TecmaLogicOp,
            sizeof(GraphicsSettings.TecmaPipelineColorBlendAttachment) / sizeof(VkPipelineColorBlendAttachmentState),
            &GraphicsSettings.TecmaPipelineColorBlendAttachment,
            *GraphicsSettings.TecmaBlendConstants
        };
    }

    void TecmaVkPipelineSupport::InitPipelineDepthStencilState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        if(
            GraphicsSettings.TecmaFront.has_value() &&
            GraphicsSettings.TecmaBack.has_value() &&
            GraphicsSettings.TecmaMinDepthBounds.has_value() &&
            GraphicsSettings.TecmaMaxDepthBounds.has_value() &&
            GraphicsSettings.TecmaDepthBoundsTestEnable == VK_TRUE &&
            GraphicsSettings.TecmaStencilTestEnable == VK_TRUE
        ) {
            PipelineDepthStencilState = VkPipelineDepthStencilStateCreateInfo{
                .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .depthTestEnable = GraphicsSettings.TecmaDepthTestEnable,
                .depthWriteEnable = GraphicsSettings.TecmaDepthWriteEnable,
                .depthCompareOp = GraphicsSettings.TecmaCompareOp,
                .depthBoundsTestEnable = GraphicsSettings.TecmaDepthBoundsTestEnable,
                .stencilTestEnable = GraphicsSettings.TecmaStencilTestEnable,
                .front = GraphicsSettings.TecmaFront.value(),
                .back = GraphicsSettings.TecmaBack.value(),
                .minDepthBounds = GraphicsSettings.TecmaMinDepthBounds.value(),
                .maxDepthBounds = GraphicsSettings.TecmaMaxDepthBounds.value()
            };
        }
        else if(
            !GraphicsSettings.TecmaFront.has_value() &&
            !GraphicsSettings.TecmaBack.has_value() &&
            !GraphicsSettings.TecmaMinDepthBounds.has_value() &&
            !GraphicsSettings.TecmaMaxDepthBounds.has_value() &&
            GraphicsSettings.TecmaDepthBoundsTestEnable == VK_FALSE &&
            GraphicsSettings.TecmaStencilTestEnable == VK_FALSE
        ) {
            PipelineDepthStencilState = VkPipelineDepthStencilStateCreateInfo{
                .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .depthTestEnable = GraphicsSettings.TecmaDepthTestEnable,
                .depthWriteEnable = GraphicsSettings.TecmaDepthWriteEnable,
                .depthCompareOp = GraphicsSettings.TecmaCompareOp,
                .depthBoundsTestEnable = GraphicsSettings.TecmaDepthBoundsTestEnable,
                .stencilTestEnable = GraphicsSettings.TecmaStencilTestEnable,
            };
        }
        else if(
            !GraphicsSettings.TecmaFront.has_value() &&
            !GraphicsSettings.TecmaBack.has_value() &&
            GraphicsSettings.TecmaMinDepthBounds.has_value() &&
            GraphicsSettings.TecmaMaxDepthBounds.has_value() &&
            GraphicsSettings.TecmaDepthBoundsTestEnable == VK_TRUE &&
            GraphicsSettings.TecmaStencilTestEnable == VK_FALSE
        ) {
            PipelineDepthStencilState = VkPipelineDepthStencilStateCreateInfo{
                .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .depthTestEnable = GraphicsSettings.TecmaDepthTestEnable,
                .depthWriteEnable = GraphicsSettings.TecmaDepthWriteEnable,
                .depthCompareOp = GraphicsSettings.TecmaCompareOp,
                .depthBoundsTestEnable = GraphicsSettings.TecmaDepthBoundsTestEnable,
                .stencilTestEnable = GraphicsSettings.TecmaStencilTestEnable,
                .minDepthBounds = GraphicsSettings.TecmaMinDepthBounds.value(),
                .maxDepthBounds = GraphicsSettings.TecmaMaxDepthBounds.value()
            };
        }
        else if(
            GraphicsSettings.TecmaFront.has_value() &&
            GraphicsSettings.TecmaBack.has_value() &&
            !GraphicsSettings.TecmaMinDepthBounds.has_value() &&
            !GraphicsSettings.TecmaMaxDepthBounds.has_value() &&
            GraphicsSettings.TecmaDepthBoundsTestEnable == VK_FALSE &&
            GraphicsSettings.TecmaStencilTestEnable == VK_TRUE
        ) {
            PipelineDepthStencilState = VkPipelineDepthStencilStateCreateInfo{
                .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0,
                .depthTestEnable = GraphicsSettings.TecmaDepthTestEnable,
                .depthWriteEnable = GraphicsSettings.TecmaDepthWriteEnable,
                .depthCompareOp = GraphicsSettings.TecmaCompareOp,
                .depthBoundsTestEnable = GraphicsSettings.TecmaDepthBoundsTestEnable,
                .stencilTestEnable = GraphicsSettings.TecmaStencilTestEnable,
                .front = GraphicsSettings.TecmaFront.value(),
                .back = GraphicsSettings.TecmaBack.value()
            };
        }
        else 
            throw std::runtime_error("PipelineDepthStencilState is not set properly!");

    }

    void TecmaVkPipelineSupport::InitPipelineInputAssemblyState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineInputAssemblyState = VkPipelineInputAssemblyStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.TecmaTopology,
            GraphicsSettings.TecmaPrimitiveRestart
        };

    }

    void TecmaVkPipelineSupport::InitPipelineMultisampleState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineMultisampleState = VkPipelineMultisampleStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.TecmaSample,
            GraphicsSettings.TecmaSampleShadingEnable,
            GraphicsSettings.TecmaMinSampleShading,
            &GraphicsSettings.TecmaSampleMask,
            GraphicsSettings.TecmaAlphaToCoverageEnable,
            GraphicsSettings.TecmaAlphaToOneEnable
        };

    }

    void TecmaVkPipelineSupport::InitPipelineRasterizationState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineRasterizationState = VkPipelineRasterizationStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.TecmaDepthClampEnable,
            GraphicsSettings.TecmaRasterizerDiscardEnable,
            GraphicsSettings.TecmaPolygonMode,
            GraphicsSettings.TecmaCullMode,
            GraphicsSettings.TecmaFrontFace,
            GraphicsSettings.TecmaDepthBiasEnable,
            GraphicsSettings.TecmaDepthBiasConstantFactor,
            GraphicsSettings.TecmaDepthBiasClamp,
            GraphicsSettings.TecmaDepthBiasSlopeFactor,
            GraphicsSettings.TecmaLineWidth
        };

    }

    void TecmaVkPipelineSupport::InitPipelineTessellationState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineTessellationState = VkPipelineTessellationStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO,
            nullptr,
            0,
            GraphicsSettings.TecmaPatchControlPoints
        };

    }

    void TecmaVkPipelineSupport::InitPipelineVertexInputState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        assert(
            GraphicsSettings.TecmaInputBindings.size() > 0 || 
            GraphicsSettings.TecmaInputAttributes.size()
        );

        PipelineVertexInputState = VkPipelineVertexInputStateCreateInfo{
            VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
            nullptr,
            0,
            static_cast<uint32_t>(GraphicsSettings.TecmaInputBindings.size()),
            GraphicsSettings.TecmaInputBindings.data(),
            static_cast<uint32_t>(GraphicsSettings.TecmaInputAttributes.size()),
            GraphicsSettings.TecmaInputAttributes.data()
        };

    }

    void TecmaVkPipelineSupport::InitPipelineViewportState(
        const TecmaGraphicsSettings &GraphicsSettings
    ) {
        PipelineViewportState = VkPipelineViewportStateCreateInfo{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .viewportCount = 1,
            .scissorCount = 1,
        };

    }


    TecmaVkPipelineSupport::TecmaVkPipelineSupport(
        const VkDevice &Device,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceProperties &PhysicalDeviceProperties,
        const TecmaVkPipelineTypeFlags PipelineTypeFlag
    )   :
        DeviceProperties(PhysicalDeviceProperties)
    {
        CreateDescriptorSetsPool(
            Device
        );
        CreateDescriptorSetsLayouts(
            Device
        );
        AllocateDescriptorSets(
            Device
        );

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

            PipelineSubpass = 0;

            InitPipelineColorBlendState(
                GraphicsSettings
            );
            InitPipelineDepthStencilState(
                GraphicsSettings
            );
            InitPipelineInputAssemblyState(
                GraphicsSettings
            );
            InitPipelineMultisampleState(
                GraphicsSettings
            );
            InitPipelineRasterizationState(
                GraphicsSettings
            );
            InitPipelineTessellationState(
                GraphicsSettings
            );
            InitPipelineVertexInputState(
                GraphicsSettings
            );
            InitPipelineViewportState(
                GraphicsSettings
            );
            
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

    const VkQueue                                           &TecmaVkQueueFamilyDependencies::GetQueue(const VkQueueFlags QueueFamilyType, const uint32_t QueueIndex) const { return Queues.at(QueueFamilyType).at(QueueIndex); }

    // global getters
        
    const VkStructureType                                   &TecmaVkPipelineSupport::GetPipelineStructureType() const { return PipelineStructureType; }
    const void*                                             TecmaVkPipelineSupport::GetPipelinePointerNext() const { return PipelinePointerNext; }
    const VkPipelineCreateFlags                             &TecmaVkPipelineSupport::GetPipelineFlags() const { return PipelineFlags; }
    const int32_t                                           &TecmaVkPipelineSupport::GetPipelineBaseIndex() const { return PipelineBaseIndex; }
    const VkPipeline                                        &TecmaVkPipelineSupport::GetPipelineHandle() const { return PipelineHandle; }
    const std::vector<VkPushConstantRange>                  &TecmaVkPipelineSupport::GetPushConstantsRanges() const { return PushConstantsRanges; }                   
    const std::vector<VkDescriptorSet>                      &TecmaVkPipelineSupport::GetDescriptorSets() const { return DescriptorSets; }
    const std::vector<VkDescriptorSetLayout>                &TecmaVkPipelineSupport::GetDescriptorSetsLayouts() const { return DescriptorSetsLayouts; }               
    const VkPipelineDynamicStateCreateInfo                  &TecmaVkPipelineSupport::GetPipelineDynamicState() const { return PipelineDynamicState; }
    
    // raytracing getters

    const uint32_t                                          &TecmaVkPipelineSupport::GetRaytracingPipelineRayBounces() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineRayBounces.value(); else throw std::runtime_error("RaytracingPipelineRayBounces has no value!"); }                                      
    const std::vector<VkRayTracingShaderGroupCreateInfoKHR> &TecmaVkPipelineSupport::GetRaytracingPipelineGroups() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineGroups.value(); else throw std::runtime_error("RaytracingPipelineGroups has no value!"); } 
    const VkPipelineLibraryCreateInfoKHR                    &TecmaVkPipelineSupport::GetRaytracingPipelineLibrary() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineLibrary.value(); else throw std::runtime_error("RaytracingPipelineLibrary has no value!"); }
    const VkRayTracingPipelineInterfaceCreateInfoKHR        &TecmaVkPipelineSupport::GetRaytracingPipelineInterface() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineInterface.value(); else throw std::runtime_error("RaytracingPipelineInterface has no value!"); }
    const VkDeferredOperationKHR                            &TecmaVkPipelineSupport::GetRaytracingPipelineDeferredOperation() const { if(RaytracingPipelineRayBounces.has_value()) return RaytracingPipelineDeferredOperation.value(); else throw std::runtime_error("RaytracingPipelineDeferredOperation has no value!"); }

    // graphics getters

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