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
    #define GLM_FORCE_PACKED
    #define GLM_ENABLE_EXPERIMENTAL
        #include <glm/glm.hpp>
        #include <glm/gtc/matrix_transform.hpp> 
        #include <glm/gtx/compatibility.hpp> 
    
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
#define TMA_ENGINE_MAX_FRAMES_IN_FLIGHT                                         5

#define TMA_ENGINE_FRAME_DELTA_TIME                                             0.016666 // 60 fps per second

#define TMA_ENGINE_CAMERA_ROTATION_UNIT                                         1.0f
#define TMA_ENGINE_CAMERA_MOVEMENT_UNIT                                         0.2f

#define TMA_ENGINE_WORLD_UP                                                     glm::vec3(0.0, 1.0, 0.0)

#define TMA_ENGINE_USING_VK_COLOR_SPACE                                         VK_COLOR_SPACE_SRGB_NONLINEAR_KHR
#define TMA_ENGINE_USING_VK_FORMAT                                              VK_FORMAT_B8G8R8A8_SRGB
#define TMA_ENGINE_USING_VK_DEPTH_FORMAT                                        VK_FORMAT_D32_SFLOAT

#define TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES                                      VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_COMPUTE_QUEUE_FAMILIES                                       VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_TRANSFER_QUEUE_FAMILIES                                      VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT
#define TMA_ENGINE_VIDEO_DECODE_QUEUE_FAMILIES                                  VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT | VK_QUEUE_VIDEO_DECODE_BIT_KHR
#define TMA_ENGINE_VIDEO_ENCODE_QUEUE_FAMILIES                                  VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT | VK_QUEUE_VIDEO_ENCODE_BIT_KHR

#define TMA_ENGINE_GLSL_VERT_SPV_EXT                                            ".vert.spv"
#define TMA_ENGINE_GLSL_FRAG_SPV_EXT                                            ".frag.spv"
#define TMA_ENGINE_GLSL_COMP_SPV_EXT                                            ".comp.spv"

// JPG yapping and shit 

#define TMA_ENGINE_JPG_START                                                    0xFFD8
#define TMA_ENGINE_JPG_METADATA_START                                           0xFFE0
#define TMA_ENGINE_JPG_METADATA_END                                             0xFFEF
#define TMA_ENGINE_JPG_QUANTIZATION_TABLE                                       0xFFDB
#define TMA_ENGINE_JPG_MAIN_IMAGE_INFO                                          0xFFC0
#define TMA_ENGINE_JPG_PROGGRESIVE_DCT                                          0xFFC2
#define TMA_ENGINE_JPG_HUFFMAN_TABLE                                            0xFFC4
#define TMA_ENGINE_JPG_RESTART_INTERVAL                                         0xFFDD
#define TMA_ENGINE_JPG_START_MARKER                                             0xFFD0
#define TMA_ENGINE_JPG_END_MARKER                                               0xFFD7
#define TMA_ENGINE_JPG_IMAGE_DATA_START                                         0xFFDA
#define TMA_ENGINE_JPG_IMAGE_COMMENT                                            0xFFFE
#define TMA_ENGINE_JPG_END                                                      0xFFD9

// Queues indices

#define TMA_ENGINE_GRAPHICS_QUEUE_BASE_RENDER_INDEX 0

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

            const VkQueue                                                       &GetQueue(
                                                                                    const VkQueueFlags QueueFamilyType, 
                                                                                    const uint32_t QueueIndex
                                                                                ) const;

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
  
        void                                                                    UpdateCapabilities(
                                                                                    const VkPhysicalDevice &PhysicalDevice,
                                                                                    const VkSurfaceKHR &Surface    
                                                                                );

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
                const VkPhysicalDeviceProperties                                &PhysicalDeviceProperties,
                const TecmaVkPipelineTypeFlags                                  PipelineTypeFlag
            );

            // global getters
        
            const VkStructureType                                               &GetPipelineStructureType() const;
            const void*                                                         GetPipelinePointerNext() const;
            const VkPipelineCreateFlags                                         &GetPipelineFlags() const;
            const int32_t                                                       &GetPipelineBaseIndex() const;
            const VkPipeline                                                    &GetPipelineHandle() const;
            const std::vector<VkPushConstantRange>                              &GetPushConstantsRanges() const;                   
            const std::vector<VkDescriptorSet>                                  &GetDescriptorSets() const;
            const std::vector<VkDescriptorSetLayout>                            &GetDescriptorSetsLayouts() const;               
            const VkPipelineDynamicStateCreateInfo                              &GetPipelineDynamicState() const;
            
            // raytracing getters
        
            const uint32_t                                                      &GetRaytracingPipelineRayBounces() const;                                      
            const std::vector<VkRayTracingShaderGroupCreateInfoKHR>             &GetRaytracingPipelineGroups() const;  
            const VkPipelineLibraryCreateInfoKHR                                &GetRaytracingPipelineLibrary() const;                    
            const VkRayTracingPipelineInterfaceCreateInfoKHR                    &GetRaytracingPipelineInterface() const;            
            const VkDeferredOperationKHR                                        &GetRaytracingPipelineDeferredOperation() const; 
            
            // graphics getters 
            
            const uint32_t                                                      &GetPipelineSubpass() const;
            const VkPipelineColorBlendStateCreateInfo                           &GetPipelineColorBlendState() const;
            const VkPipelineDepthStencilStateCreateInfo                         &GetPipelineDepthStencilState() const;
            const VkPipelineInputAssemblyStateCreateInfo                        &GetPipelineInputAssemblyState() const;
            const VkPipelineMultisampleStateCreateInfo                          &GetPipelineMultisampleState() const;
            const VkPipelineRasterizationStateCreateInfo                        &GetPipelineRasterizationState() const;
            const VkPipelineTessellationStateCreateInfo                         &GetPipelineTessellationState() const;
            const VkPipelineVertexInputStateCreateInfo                          &GetPipelineVertexInputState() const;
            const VkPipelineViewportStateCreateInfo                             &GetPipelineViewportState() const;

            void                                                                CleanVkPipelineSupportStruct(
                                                                                    const VkDevice &Device
                                                                                );

            void                                                                AddPushConstantsRange( 
                                                                                    uint32_t Offset,
                                                                                    uint32_t Size,
                                                                                    VkShaderStageFlags Stages
                                                                                );  

            void                                                                WriteImageToDescriptorSets(
                                                                                    const VkCommandBuffer &Commandbuffer,
                                                                                    const VkImage &Image,
                                                                                    const VkDevice &Device,
                                                                                    const VkImageView &ImageView,
                                                                                    const VkImageLayout &ImageLayout,
                                                                                    const VkSampler &Sampler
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
            VkPipelineDynamicStateCreateInfo                                    PipelineDynamicState;                   // dynamic states

                                                                                                                        // graphics support 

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
        alignas(16) glm::mat4                                                   TecmaCameraModelMatrix;
        alignas(16) glm::mat4                                                   TecmaCameraViewMatrix;
        alignas(16) glm::mat4                                                   TecmaCameraProjectionMatrix;

        void                                                                    UpdateCameraViewMatrix(
                                                                                    const glm::vec3 &CameraPosition,
                                                                                    const glm::vec3 &CameraRotation
                                                                                );
        void                                                                    UpdateCameraProjectionMatrix(
                                                                                    const float &CameraNear,
                                                                                    const float &CameraFar,
                                                                                    const float &CameraAspectRatio,
                                                                                    const float &CameraFovY
                                                                                );
        void                                                                    UpdateCameraModelMatrix();

    };

    struct TecmaCameraSettings  {       // camera settings
        float                                                                   TecmaCameraFar;
        float                                                                   TecmaCameraNear;
        float                                                                   TecmaCameraFovY;
        float                                                                   TecmaCameraAspectRatio;
        
        glm::vec3                                                               TecmaCameraPosition;
        glm::vec3                                                               TecmaCameraRotation;

    };

    struct TecmaCameraControls  {
        TecmaCameraControls();

        const int &GetMoveForward() const;
        const int &GetMoveLeft() const;
        const int &GetMoveRight() const;
        const int &GetMoveBackward() const;
        const int &GetMoveUp() const;
        const int &GetMoveDown() const;
        const int &GetRotateUp() const;
        const int &GetRotateLeft() const;
        const int &GetRotateRight() const;
        const int &GetRotateDown() const;
        const int &GetRollLeft() const;
        const int &GetRollRight() const;

        private:

            int MoveForward;
            int MoveLeft;
            int MoveRight;
            int MoveBackward;
            int MoveUp;
            int MoveDown;
            int RotateUp;
            int RotateLeft;
            int RotateRight;
            int RotateDown;
            int RollLeft;
            int RollRight;

    };

    struct TecmaVertex  {               // single vertex data uv, pos, normal etc.
        alignas(16) glm::vec3                                                   TecmaVertexPosition;
        alignas(16) glm::vec3                                                   TecmaVertexNormal;
        alignas(8)  glm::vec2                                                   TecmaVertexTextureUv;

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

    class TecmaCore {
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
            TecmaVkSwapchainSupport                                             &GetSwapchainSupport();
            const TecmaGraphicsSettings                                         &GetGraphicsSettings() const;

            void InitSwapchainSupport(                              
                const VkPhysicalDevice                                          &PhysicalDevice,
                const VkSurfaceKHR                                              &Surface
            );                              

            void InitVulkanDependencies(                                
                const VkInstance                                                &Instance,
                const VkDevice                                                  &Device
            );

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
            const std::string                                                   InitAppName(
                                                                                    const std::string &AppName,
                                                                                    const uint32_t &AppMajorVersion,
                                                                                    const uint32_t &AppMinorVersion,
                                                                                    const uint32_t &AppPatchVersion
                                                                                );

    };

    uint32_t FindMemoryTypeIndex(
        const VkPhysicalDevice                                                  &PhysicalDevice,
        const uint32_t                                                          TypeFilter,          
        const VkMemoryPropertyFlags                                             Properties,
        const VkPhysicalDeviceMemoryProperties                                  &PhysicalDeviceMemoryProperties  
    );

    float Convexity2D(
        glm::vec2 V1,
        glm::vec2 V2
    );

    bool IsPoint2DInTriangle2D(
        glm::vec2 Suspect,
        std::tuple<glm::vec2, glm::vec2, glm::vec2> Triangle
    );

};

/*

struct TmaInstanceCreateInfo;
struct TmaSurfaceCreateInfo;
struct TmaDeviceCreateInfo;
struct TmaSwapchainCreateInfo;
struct TmaPipelineCreateInfo;
struct TmaRenderSystemCreateInfo;
struct TmaBufferCreateInfo;
struct TmaModelCreateInfo;

struct TmaInstance;
struct TmaSurface;
struct TmaDevice;
struct TmaSwapchain;
struct TmaPipeline;
struct TmaRenderSystem;
struct TmaBuffer;
struct TmaModel;

*/

#endif
