#ifndef TECMA_ENGINE_CORE_HPP
#define TECMA_ENGINE_CORE_HPP

#if defined(__WIN32) || defined(__WIN64)
    #define VK_USE_PLATFORM_WIN32_KHR
#elif defined(__linux__)
    #define VK_USE_PLATFORM_XLIB_KHR
        #include <X11/Xlib.h>
        #include <vulkan/vulkan.h>
        #include <vulkan/vulkan_xlib.h>
    
    #define GLM_FORCE_RADIANS
    #define GLM_FORCE_DEPTH_ZERO_TO_ONE
        #include <glm/glm.hpp>
    
    #define GLFW_INCLUDE_VULKAN
    #define GLFW_EXPOSE_NATIVE_X11
        #include <glfw3.h>
        #include <glfw3native.h>

    #define TMA_SYSTEM_SURFACE_NAME VK_KHR_XLIB_SURFACE_EXTENSION_NAME

        #include <unistd.h>

#endif

#include <iostream>
#include <array>
#include <algorithm>
#include <vector>
#include <cstring>
#include <utility>
#include <string>
#include <memory>
#include <optional>
#include <unordered_map>
#include <filesystem>

namespace TecmaEngine   {
// VkApplicationCreateInfo dependencies lmao

#define TMA_ENGINE_VERSION_MAJOR                                                1
#define TMA_ENGINE_VERSION_MINOR                                                0
#define TMA_ENGINE_VERSION_PATCH                                                0
#define TMA_ENGINE_VERSION                                                      VK_MAKE_VERSION(TMA_ENGINE_VERSION_MAJOR, TMA_ENGINE_VERSION_MINOR, TMA_ENGINE_VERSION_PATCH)
#define TMA_ENGINE_USING_VK_VERSION                                             VK_API_VERSION_1_4
#define TMA_ENGINE_NAME                                                         "Tecma Engine"

// engine constant dependencies and other bullshit

#ifndef NDEBUG
    static constexpr const bool                                                 AreValidationLayersEnabled = true;
    const std::vector<const char*>                                              ValidationLayers = {
                                                                                    "VK_LAYER_KHRONOS_validation"                                       
                                                                                };                                  

    #define TMA_MESSAGE_STATUS_ERROR                                            "[ ERROR   ]"
    #define TMA_MESSAGE_STATUS_WARNING                                          "[ WARNING ]"

#else                                   
    static constexpr const bool                                                 AreValidationLayersEnabled = false;
#endif

#define TMA_ENGINE_MIN_WINDOW_WIDTH                                             600
#define TMA_ENGINE_MIN_WINDOW_HEIGHT                                            300
#define TMA_ENGINE_MAX_FRAMES_IN_FLIGHT                                         2
#define TMA_ENGINE_STEP_SIZE                                                    0.01

#define TMA_ENGINE_FRAME_DELTA_TIME                                             0.016666f // 60 fps per second

#define TMA_ENGINE_USING_VK_COLOR_SPACE                                         VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
#define TMA_ENGINE_USING_VK_FORMAT                                              VK_FORMAT_B8G8R8A8_SRGB
#define TMA_ENGINE_USING_VK_DEPTH_FORMAT                                        VK_FORMAT_D32_SFLOAT

#define TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES                                      VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_COMPUTE_QUEUE_FAMILIES                                       VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_TRANSFER_QUEUE_FAMILIES                                      VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES                                  VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT | VK_QUEUE_VIDEO_DECODE_BIT_KHR
#define TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES                                  VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT | VK_QUEUE_VIDEO_ENCODE_BIT_KHR


// storage structs type of shit

    enum TecmaRenderSystemTypeFlags {
        TecmaRenderSystemRayCasting                                             = 0,
        TecmaRenderSystemTwoDimensional                                         = 1,
        TecmaRenderSystemThreeDimensional                                       = 2,
        TecmaRenderSystemTwoDimensionalSimulation                               = 3,
        TecmaRenderSystemThreeDimensionalSimulation                             = 4,

    };

    enum TecmaVkPipelineTypeFlags {     // types of pipeline and shit
        TecmaVkGraphicsPipeline                                                 = 0,
        TecmaVkComputePipeline                                                  = 1,
        TecmaVkRayTracingPipeline                                               = 2,

    };

    struct TecmaVkPhysicalDeviceInformations    {
        VkPhysicalDeviceProperties                                              PhysicalDeviceProperties;
        VkPhysicalDeviceFeatures                                                PhysicalDeviceFeatures;
        VkPhysicalDeviceMemoryProperties                                        PhysicalDeviceMemoryProperties;
        
    };

    struct TecmaVkQueueFamilyDependencies    {
            const uint32_t                                                      &GetQueueFamilyIndex(
                                                                                    const VkQueueFlags &QueueFlag
                                                                                ) const;

            std::vector<uint32_t>                                               GetQueueFamilyIndices() const;

            std::vector<VkDeviceQueueCreateInfo>                                QueueFamiliesCreateInfos;
            std::vector<std::pair<uint32_t, VkQueueFlags>>                      QueueFamiliesIndices;
            std::vector<std::vector<float>>                                     QueuePriorities;
            std::unordered_map<VkQueueFlags, std::vector<VkQueue>>              Queues;

    };

    struct TecmaVkSwapchainSupport  {
        VkSurfaceCapabilitiesKHR                                                Capabilities;
        VkPresentModeKHR                                                        PresentMode;
        
        std::vector<VkAttachmentDescription>                                    RenderPassAttachmentsDescriptions;
        std::vector<VkSubpassDescription>                                       RenderPassSubpassDescriptions;
        std::vector<VkSubpassDependency>                                        RenderPassSubpassDependencies;
  
    };

    struct TecmaGraphicsSettings    {
        
        TecmaGraphicsSettings();
        
        // Color blend settings section

        VkBool32                                                                TecmaLogicOpEnaled;                                   
        VkLogicOp                                                               TecmaLogicOp;                                         
        VkPipelineColorBlendAttachmentState                                     TecmaPipelineColorBlendAttachment;
        float                                                                   TecmaBlendConstants[4];
        VkBool32                                                                TecmaDepthTestEnable;
        VkBool32                                                                TecmaDepthWriteEnable;
        
        // Depth settings section
        
        VkCompareOp                                                             TecmaCompareOp;
        VkBool32                                                                TecmaDepthBoundsTestEnable;
        VkBool32                                                                TecmaStencilTestEnable;
        std::optional<VkStencilOpState>                                         TecmaFront;
        std::optional<VkStencilOpState>                                         TecmaBack;
        std::optional<float>                                                    TecmaMinDepthBounds;
        std::optional<float>                                                    TecmaMaxDepthBounds;
        
        // Topology settings section
        
        VkPrimitiveTopology                                                     TecmaTopology;
        VkBool32                                                                TecmaPrimitiveRestart;
        
        // Multisample settings section
        
        VkSampleCountFlagBits                                                   TecmaSample;
        VkBool32                                                                TecmaSampleShadingEnable;
        float                                                                   TecmaMinSampleShading;
        VkSampleMask                                                            TecmaSampleMask;
        VkBool32                                                                TecmaAlphaToCoverageEnable;
        VkBool32                                                                TecmaAlphaToOneEnable;
        
        // Rasterization settings section

        VkBool32                                                                TecmaDepthClampEnable;
        VkBool32                                                                TecmaRasterizerDiscardEnable;
        VkPolygonMode                                                           TecmaPolygonMode;
        VkCullModeFlags                                                         TecmaCullMode;
        VkFrontFace                                                             TecmaFrontFace;
        VkBool32                                                                TecmaDepthBiasEnable;
        float                                                                   TecmaDepthBiasConstantFactor;
        float                                                                   TecmaDepthBiasClamp;
        float                                                                   TecmaDepthBiasSlopeFactor;
        float                                                                   TecmaLineWidth;

        // Tessellation settings section

        uint32_t                                                                TecmaPatchControlPoints;

        // Vertex input settings section

        std::vector<VkVertexInputBindingDescription>                            TecmaInputBindings;
        std::vector<VkVertexInputAttributeDescription>                          TecmaInputAttributes;

        private:

        void                                                                    InitTecmaPipelineColorBlendAttachment();

    };

    struct TecmaVkPipelineSupport   {
            TecmaVkPipelineSupport(
                const VkDevice                                                  &Device,
                const TecmaGraphicsSettings                                     &GraphicsSettings,
                const VkRenderPass                                              &RenderPass,
                const VkPhysicalDeviceProperties                                &PhysicalDeviceProperties,
                const TecmaVkPipelineTypeFlags                                  PipelineTypeFlag,
                const std::string                                               &PipelineShaderFilesPath 
            );

            // global getters
        
            const VkStructureType                                               &GetPipelineStructureType() const;
            const void*                                                         GetPipelinePointerNext() const;
            const VkPipelineCreateFlags                                         &GetPipelineFlags() const;
            const int32_t                                                       &GetPipelineBaseIndex() const;
            const VkPipeline                                                    &GetPipelineHandle() const;
            const std::vector<VkPushConstantRange>                              &GetPushConstantsRanges() const;                   
            const std::vector<VkDescriptorSetLayout>                            &GetDescriptorSetsLayouts() const;               
            const std::vector<VkPipelineShaderStageCreateInfo>                  &GetShaderModules() const;             
            const VkPipelineDynamicStateCreateInfo                              &GetPipelineDynamicState() const;
            
            // raytracing getters
        
            const uint32_t                                                      &GetRaytracingPipelineRayBounces() const;                                      
            const std::vector<VkRayTracingShaderGroupCreateInfoKHR>             &GetRaytracingPipelineGroups() const;  
            const VkPipelineLibraryCreateInfoKHR                                &GetRaytracingPipelineLibrary() const;                    
            const VkRayTracingPipelineInterfaceCreateInfoKHR                    &GetRaytracingPipelineInterface() const;            
            const VkDeferredOperationKHR                                        &GetRaytracingPipelineDeferredOperation() const; 
            
            // graphics getters 
            
            const VkRenderPass                                                  &GetPipelineRenderPass() const;
            const uint32_t                                                      &GetPipelineSubpass() const;
            const VkPipelineColorBlendStateCreateInfo                           &GetPipelineColorBlendState() const;
            const VkPipelineDepthStencilStateCreateInfo                         &GetPipelineDepthStencilState() const;
            const VkPipelineInputAssemblyStateCreateInfo                        &GetPipelineInputAssemblyState() const;
            const VkPipelineMultisampleStateCreateInfo                          &GetPipelineMultisampleState() const;
            const VkPipelineRasterizationStateCreateInfo                        &GetPipelineRasterizationState() const;
            const VkPipelineTessellationStateCreateInfo                         &GetPipelineTessellationState() const;
            const VkPipelineVertexInputStateCreateInfo                          &GetPipelineVertexInputState() const;
            const VkPipelineViewportStateCreateInfo                             &GetPipelineViewportState() const;

            void CleanVkPipelineSupportStruct(
                const VkDevice &Device
            );

            void AddPushConstantsRange( 
                uint32_t                                                        Offset,
                uint32_t                                                        Size,
                VkShaderStageFlags                                              Stages
            );  

        private:    
            const VkPhysicalDeviceProperties                                    &DeviceProperties;
            VkDescriptorPool                                                    DescriptorPool;
            std::vector<VkDescriptorSetLayoutBinding>                           Bindings;
            std::vector<VkDescriptorSetLayout>                                  DescriptorSetsLayouts;
            std::vector<VkDescriptorSet>                                        DescriptorSets;

                                                                                                                        // global support   

            VkStructureType                                                     PipelineStructureType;
            void*                                                               PipelinePointerNext;
            VkPipelineCreateFlags                                               PipelineFlags;
            int32_t                                                             PipelineBaseIndex;
            VkPipeline                                                          PipelineHandle;
            std::vector<VkPushConstantRange>                                    PushConstantsRanges;                    // constants we throw to shaders
            std::vector<VkPipelineShaderStageCreateInfo>                        ShaderModules;                          // shaders
            VkPipelineDynamicStateCreateInfo                                    PipelineDynamicState;                   // dynamic states

                                                                                                                        // graphics support 

            std::optional<std::reference_wrapper<const VkRenderPass>>           PipelineRenderPass;
            std::optional<uint32_t>                                             PipelineSubpass;
            std::optional<VkPipelineColorBlendStateCreateInfo>                  PipelineColorBlendState;
            std::optional<VkPipelineDepthStencilStateCreateInfo>                PipelineDepthStencilState;
            std::optional<VkPipelineInputAssemblyStateCreateInfo>               PipelineInputAssemblyState;
            std::optional<VkPipelineMultisampleStateCreateInfo>                 PipelineMultisampleState;
            std::optional<VkPipelineRasterizationStateCreateInfo>               PipelineRasterizationState;
            std::optional<VkPipelineTessellationStateCreateInfo>                PipelineTessellationState;
            std::optional<VkPipelineVertexInputStateCreateInfo>                 PipelineVertexInputState;
            std::optional<VkPipelineViewportStateCreateInfo>                    PipelineViewportState;

                                                                                                                        // raytracing support

            std::optional<uint32_t>                                             RaytracingPipelineRayBounces;           // lifetime of a ray - how many times it will bounce off something before its lifetime ends the higher value the bigger resources usage etc.
            std::optional<std::vector<VkRayTracingShaderGroupCreateInfoKHR>>    RaytracingPipelineGroups;               // Groups etc.
            std::optional<VkPipelineLibraryCreateInfoKHR>                       RaytracingPipelineLibrary;              // libs etc.
            std::optional<VkRayTracingPipelineInterfaceCreateInfoKHR>           RaytracingPipelineInterface;            // that one is obvious
            std::optional<VkDeferredOperationKHR>                               RaytracingPipelineDeferredOperation;    // Asynchronous operations (useful)

            void                                                                CreateDescriptorSetsPool(
                                                                                    const VkDevice &Device
                                                                                );
            void                                                                InitBindings();
            void                                                                CreateDescriptorSetsLayouts(
                                                                                    const VkDevice &Device
                                                                                );
            void                                                                AllocateDescriptorSets(
                                                                                    const VkDevice &Device    
                                                                                );
            const std::vector<VkDynamicState>                                   GetDynamicStates();
            void                                                                InitShaders(
                                                                                    const std::string &PipelineShadersPath
                                                                                );
            void                                                                InitPipelineColorBlendState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineDepthStencilState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineInputAssemblyState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineMultisampleState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineRasterizationState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineTessellationState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineVertexInputState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );
            void                                                                InitPipelineViewportState(
                                                                                    const TecmaGraphicsSettings &GraphicsSettings
                                                                                );

    };

    struct TecmaCameraUniformBuffer {                                                                                   // camera ubo (vertex shader)
        glm::mat4                                                               TecmaCameraModelMatrix;
        glm::mat4                                                               TecmaCameraViewMatrix;
        glm::mat4                                                               TecmaCameraProjectionMatrix;

    };

    struct TecmaCameraSettings  {       // camera settings
        float                                                                   TecmaCameraFar;
        float                                                                   TecmaCameraNear;
        float                                                                   TecmaCameraFovX;
        float                                                                   TecmaCameraFovY;
        float                                                                   TecmaCameraAspectRatio;
        
        glm::vec3                                                               TecmaCameraPosition;
        glm::vec3                                                               TecmaCameraRotation;

    };

    struct TecmaVertex  {               // single vertex data uv, pos, normal etc.
        glm::vec3                                                               TecmaVertexPosition;
        glm::vec3                                                               TecmaVertexNormal;
        glm::vec2                                                               TecmaVertexTextureUv;

        static const std::vector<VkVertexInputBindingDescription>               InitTecmaInputBindings();            
        static const std::vector<VkVertexInputAttributeDescription>             InitTecmaInputAttributes();

    };

    struct TecmaPolygon {       // basic structure of rendered models
        TecmaVertex                                                             VertexA;
        TecmaVertex                                                             VertexB;
        TecmaVertex                                                             VertexC;

    };

    #ifndef NDEBUG
        extern PFN_vkCreateDebugUtilsMessengerEXT                               vkCreateDebugUtilsMessengerEXT;
        extern PFN_vkCreateDebugReportCallbackEXT                               vkCreateDebugReportCallbackEXT; 
    #endif                          

    extern PFN_vkCreateRayTracingPipelinesKHR                                   vkCreateRayTracingPipelinesKHR; 

    class TecmaFileManager  {
        public:
            TecmaFileManager();

            void* const                                                         &GetFileData(const std::string &FileName) const;

            const bool                                                          DoesFileExist(
                                                                                    const std::string &Path
                                                                                );

            void                                                                CreateFileWithContent(
                                                                                    const std::string &Directory,
                                                                                    const std::string &FileName,
                                                                                    const std::string &FileExtension,
                                                                                    const void*       FileContent
                                                                                );

            void                                                                ReadFile(
                                                                                    const std::string &FilePath
            );

            void                                                                ReadAllFilesFrom(
                                                                                    const std::string &FilesDirectory,
                                                                                    const std::vector<std::string> &FileExtensions
                                                                                );

        private:

            std::vector<std::pair<void*, std::string>>                          FileData;

    };

    class TecmaCore :
        TecmaFileManager
    {
        public:
            TecmaCore(
                uint32_t                                                        AppMajorVersion,
                uint32_t                                                        AppMinorVersion,
                uint32_t                                                        AppPatchVersion,
                const std::string                                               &AppName
            );

            const VkApplicationInfo                                             &GetApplicationInfo() const;
            const uint32_t                                                      &GetApplicationVersion() const;
            const std::string                                                   &GetApplicationName() const;
            const std::vector<const char*>                                      &GetInstanceExtensions() const;
            const std::vector<const char*>                                      &GetDeviceExtensions() const;
            TecmaVkPhysicalDeviceInformations                                   &GetPhysicalDeviceInformations();
            const TecmaVkSwapchainSupport                                       &GetSwapchainSupport() const;
            const TecmaGraphicsSettings                                         &GetGraphicsSettings() const;

            void InitSwapchainSupport(                              
                const VkPhysicalDevice                                          &PhysicalDevice,
                const VkSurfaceKHR                                              &Surface
            );                              

            void InitVulkanDependencies(                                
                const VkInstance                                                &Instance,
                const VkDevice                                                  &Device
            );

            static TecmaFileManager                                                    FileManager;

        private:
            VkApplicationInfo                                                   AppInfo;
            const uint32_t                                                      TecmaApplicationVersion;
            const std::string                                                   TecmaApplicationName;

            const std::vector<const char*>                                      InstanceExtensions = {
                                                                                    VK_KHR_SURFACE_EXTENSION_NAME,
                                                                                    TMA_SYSTEM_SURFACE_NAME
                                                                                };
            const std::vector<const char*>                                      DeviceExtensions = {
                                                                                    VK_KHR_SWAPCHAIN_EXTENSION_NAME
                                                                                };

            TecmaVkPhysicalDeviceInformations                                   PhysicalDeviceInformations;
            TecmaVkSwapchainSupport                                             SwapchainSupport;
            TecmaGraphicsSettings                                               GraphicsSettings;

            VkAttachmentReference                                               ColorReference{};
            VkAttachmentReference                                               DepthReference{};
            VkAttachmentReference                                               ResolveReference{};

            #ifndef NDEBUG                              
                void                                                            AreValidationLayersSupported();
                void                                                            CreateDebugUtils();
                void                                                            CreateDebugReportCallback();
            #endif

            void InitPresentMode(
                const VkPhysicalDevice                                          &PhysicalDevice,
                const VkSurfaceKHR                                              &Surface
            );                              

            void InitCapabilities(                              
                const VkPhysicalDevice                                          &PhysicalDevice,
                const VkSurfaceKHR                                              &Surface
            );                              

            void                                                                InitRenderPassDependencies();

    };

    uint32_t FindMemoryTypeIndex(
        const VkPhysicalDevice                                                  &PhysicalDevice,
        const uint32_t                                                          TypeFilter,          
        const VkMemoryPropertyFlags                                             Properties,
        const VkPhysicalDeviceMemoryProperties                                  &PhysicalDeviceMemoryProperties  
    );

};

#endif
