#include "tecma_core.hpp"

namespace __TECMA__ {
    void __vulkan_status_messenger__(
        VkResult __result__, 
        VkObjectType __type__, 
        void* __object_pointer__, 
        __VULKAN_FUNCTION_FLAGS__ __flag__
    )   {
        if(
            __result__ == VK_SUCCESS && 
            __flag__ == __CREATE__ 
        )   {    
            std::cout << __result__ << " " << __type__ << std::endl; 
        
        }
        else if(
            __result__ != VK_SUCCESS &&
            __flag__ == __CREATE__
        )   {
            std::cout << "sus: " << __result__ << " " << __type__ << std::endl;
        }

    }

    void __error_messenger__(
        __TECMA_ERROR_FLAG_BITS__ __error__
    )   {
        if(__error__ & __ERROR_FAILED_GLFW_INIT__) { throw std::runtime_error("failed glfw init!"); }
        else if(__error__ & __ERROR_FAILED_CREATION_GLFW_WINDOW__) { throw std::runtime_error("failed glfw window creation!"); }
        else if(__error__ & __ERROR_VALIDATION_LAYERS_ENABLED_BUT_NOT_PRESENT__) { throw std::runtime_error("validation layers are enabled, but not present!"); }
        else if(__error__ & __ERROR_NOT_ALL_INSTANCE_EXTENSIONS_SUPPORTED__) { throw std::runtime_error("provided extensions of instance are not supported!"); }
        else if(__error__ & __ERROR_NOT_ALL_DEVICE_EXTENSIONS_SUPPORTED__) { throw std::runtime_error("provided extensions of device are not supported!"); }
        else if(__error__ & __ERROR_QUEUE_FAMILY_COUNT_IS_ZERO__) { throw std::runtime_error("queue families count is zero!"); }
        else if(__error__ & __ERROR_THERE_IS_NO_QUEUE_FAMILY_CREATE_INFO__) { throw std::runtime_error("queue families create infos is zero!"); }
        else if(__error__ & __ERROR_FAILED_CREATION_OF_DEVICE_CLASS__) { throw std::runtime_error("failed to create device class!"); }

    }

    VkFormat __find_depth_format__(
        VkPhysicalDevice __physical_device__
    )   {
        const std::vector<VkFormat>& __candidates__ =  { VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT };
        VkImageTiling __tiling__ =  VK_IMAGE_TILING_OPTIMAL;
        VkFormatFeatureFlags __features__ = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT;

        for (VkFormat format : __candidates__) {
            VkFormatProperties __props__;
            vkGetPhysicalDeviceFormatProperties(__physical_device__, format, &__props__);
    
            if (__tiling__ == VK_IMAGE_TILING_LINEAR && (__props__.linearTilingFeatures & __features__) == __features__)
                return format;
            else if (__tiling__ == VK_IMAGE_TILING_OPTIMAL && (__props__.optimalTilingFeatures & __features__) == __features__)
                return format;
        }
    
        throw std::runtime_error("Failed to find supported depth format!");

    }

    uint32_t __find_memory_type__(
        uint32_t __type_filter__, 
        VkMemoryPropertyFlags __properties__, 
        VkPhysicalDeviceMemoryProperties __memory_properties__
    ) {
        for (uint32_t i = 0; i < __memory_properties__.memoryTypeCount; i++) {
            if ((__type_filter__ & (1 << i)) &&
                (__memory_properties__.memoryTypes[i].propertyFlags & __properties__) == __properties__) {
                return i;
            }
        }
    
        throw std::runtime_error("Failed to find suitable memory type!");
    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__init_components__(
        const VkPipeline &__base_handle__,
        uint32_t __base_index__,
        uint32_t __pipeline_subpass__,
        __PIPELINE_BLEND_SETTINGS_FLAGS__ __blend_flag__,
        __DEPTH_STENCIL_FLAGS__ __depth_stencil_flag__,
        std::vector<VkDynamicState> __dynamic_states__,
        VkPrimitiveTopology __topology__,
        __MSAA_SETTINGS__ __msaa_flag__
    ) {
        this->__p_next__ = nullptr;
        this->__flags__ = 0;
        this->__subpass__ = __pipeline_subpass__;

        if(__base_handle__ == VK_NULL_HANDLE)   {
            this->__base_pipeline_handle__ = VK_NULL_HANDLE; 
            this->__base_pipeline_index__ = -1;
        }
        else{
            this->__base_pipeline_handle__ = __base_handle__; 
            this->__base_pipeline_index__ = __base_index__;

        }

        __create_blend_state__(__blend_flag__);
        __create_depth_stencil__(__depth_stencil_flag__);
        __create_dynamic_state__(__dynamic_states__);
        __create_input_assembly_state__(__topology__);
        __create_multisample_state__(__msaa_flag__);
        __create_vertex_input_state__();

        this->__rasterization_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        this->__rasterization_state_info__.depthClampEnable = VK_FALSE;
        this->__rasterization_state_info__.rasterizerDiscardEnable = VK_FALSE;
        this->__rasterization_state_info__.polygonMode = VK_POLYGON_MODE_FILL;
        this->__rasterization_state_info__.cullMode = VK_CULL_MODE_BACK_BIT;
        this->__rasterization_state_info__.frontFace = VK_FRONT_FACE_CLOCKWISE;
        this->__rasterization_state_info__.depthBiasEnable = VK_FALSE;
        this->__rasterization_state_info__.lineWidth = 1.0f;
        this->__rasterization_state_info__.polygonMode = VK_POLYGON_MODE_FILL;
        this->__rasterization_state_info__.frontFace = VK_FRONT_FACE_CLOCKWISE;
        this->__rasterization_state_info__.depthBiasClamp = 0.0f;
        this->__rasterization_state_info__.depthBiasSlopeFactor = 0.0f;

        this->__tessellation_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO;
        this->__tessellation_state_info__.pNext = nullptr;
        this->__tessellation_state_info__.flags = 0;
        this->__tessellation_state_info__.patchControlPoints = 3;

        this->__viewport_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        this->__viewport_state_info__.pNext = nullptr;
        this->__viewport_state_info__.flags = 0;
        this->__viewport_state_info__.viewportCount = 1;
        this->__viewport_state_info__.scissorCount = 1;

    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_blend_state__(
        __PIPELINE_BLEND_SETTINGS_FLAGS__ __blend_flags__
    )   {

        if(__blend_flags__ == __DEFAULT__)  {
            this->__color_blend_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
            this->__color_blend_state_info__.pNext = nullptr;
            this->__color_blend_state_info__.flags = 0;
            this->__color_blend_state_info__.logicOpEnable = VK_FALSE;
            this->__color_blend_state_info__.logicOp = VK_LOGIC_OP_COPY; 
            
            VkPipelineColorBlendAttachmentState __blend_color_state__{};
            
            __blend_color_state__.blendEnable = VK_FALSE;
            __blend_color_state__.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
            __blend_color_state__.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;
            __blend_color_state__.colorBlendOp = VK_BLEND_OP_ADD;
            __blend_color_state__.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
            __blend_color_state__.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
            __blend_color_state__.alphaBlendOp = VK_BLEND_OP_ADD;
            __blend_color_state__.colorWriteMask = 
                VK_COLOR_COMPONENT_R_BIT | 
                VK_COLOR_COMPONENT_G_BIT | 
                VK_COLOR_COMPONENT_B_BIT | 
                VK_COLOR_COMPONENT_A_BIT; 

            this->__color_blend_state_info__.blendConstants[0] = 0.0f;
            this->__color_blend_state_info__.blendConstants[1] = 0.0f;
            this->__color_blend_state_info__.blendConstants[2] = 0.0f;
            this->__color_blend_state_info__.blendConstants[3] = 0.0f;
            this->__color_blend_state_info__.attachmentCount = 1; 
            this->__color_blend_state_info__.pAttachments = &__blend_color_state__; 

        }

    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_depth_stencil__(
        __DEPTH_STENCIL_FLAGS__ __flag__
    )   {
        this->__depth_stencil_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        this->__depth_stencil_state_info__.pNext = nullptr;
        this->__depth_stencil_state_info__.flags = 0;
        this->__depth_stencil_state_info__.depthTestEnable = VK_TRUE;
        this->__depth_stencil_state_info__.depthWriteEnable = VK_TRUE;
        this->__depth_stencil_state_info__.depthCompareOp = VK_COMPARE_OP_LESS;

        if(__flag__ == __NO_STENCIL_AND_NO_DEPTH_ENABLED__)   {
            this->__depth_stencil_state_info__.stencilTestEnable = VK_FALSE;
            this->__depth_stencil_state_info__.depthBoundsTestEnable = VK_FALSE;

        }
        else if(__flag__ == __NO_STENCIL_AND_DEPTH_ENABLED__)   {
            this->__depth_stencil_state_info__.stencilTestEnable = VK_FALSE;
            this->__depth_stencil_state_info__.depthBoundsTestEnable = VK_TRUE;

            this->__depth_stencil_state_info__.minDepthBounds = 0.1f;
            this->__depth_stencil_state_info__.maxDepthBounds = 0.3f;

        }
        else if(__flag__ == __STENCIL_AND_NO_DEPTH_ENABLED__)   {
            this->__depth_stencil_state_info__.stencilTestEnable = VK_TRUE;
            this->__depth_stencil_state_info__.depthBoundsTestEnable = VK_FALSE;

            this->__depth_stencil_state_info__.front.failOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.front.passOp = VK_STENCIL_OP_REPLACE;
            this->__depth_stencil_state_info__.front.depthFailOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.front.compareOp = VK_COMPARE_OP_ALWAYS;
            this->__depth_stencil_state_info__.front.reference = 1;
            this->__depth_stencil_state_info__.front.writeMask = 0xFF;
            this->__depth_stencil_state_info__.front.compareMask = 0xFF;

            this->__depth_stencil_state_info__.back.failOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.back.passOp = VK_STENCIL_OP_REPLACE;
            this->__depth_stencil_state_info__.back.depthFailOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.back.compareOp = VK_COMPARE_OP_ALWAYS;
            this->__depth_stencil_state_info__.back.reference = 0;
            this->__depth_stencil_state_info__.back.writeMask = 0xFF;
            this->__depth_stencil_state_info__.back.compareMask = 0xFF;

        }
        else if(__flag__ == __STENCIL_AND_DEPTH_ENABLED__)   {
            this->__depth_stencil_state_info__.stencilTestEnable = VK_TRUE;
            this->__depth_stencil_state_info__.depthBoundsTestEnable = VK_TRUE;

            this->__depth_stencil_state_info__.front.failOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.front.passOp = VK_STENCIL_OP_REPLACE;
            this->__depth_stencil_state_info__.front.depthFailOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.front.compareOp = VK_COMPARE_OP_ALWAYS;
            this->__depth_stencil_state_info__.front.reference = 1;
            this->__depth_stencil_state_info__.front.writeMask = 0xFF;
            this->__depth_stencil_state_info__.front.compareMask = 0xFF;

            this->__depth_stencil_state_info__.back.failOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.back.passOp = VK_STENCIL_OP_REPLACE;
            this->__depth_stencil_state_info__.back.depthFailOp = VK_STENCIL_OP_KEEP;
            this->__depth_stencil_state_info__.back.compareOp = VK_COMPARE_OP_ALWAYS;
            this->__depth_stencil_state_info__.back.reference = 0;
            this->__depth_stencil_state_info__.back.writeMask = 0xFF;
            this->__depth_stencil_state_info__.back.compareMask = 0xFF;

            this->__depth_stencil_state_info__.minDepthBounds = 0.1f;
            this->__depth_stencil_state_info__.maxDepthBounds = 0.3f;

        }

    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_dynamic_state__(
        const std::vector<VkDynamicState> &__dynamic_states__
    )   {
        this->__dynamic_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        this->__dynamic_state_info__.pNext = nullptr;
        this->__dynamic_state_info__.flags = 0;
        
        if(__dynamic_states__.size() == 0)  {
            this->__dynamic_state_info__.pDynamicStates = nullptr;
            this->__dynamic_state_info__.dynamicStateCount = 0;
        
        }
        else {
            this->__dynamic_state_info__.pDynamicStates = __dynamic_states__.data();
            this->__dynamic_state_info__.dynamicStateCount = static_cast<uint32_t>(__dynamic_states__.size());
        
        }


    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_input_assembly_state__(
        VkPrimitiveTopology __topology__
    )   {
        this->__input_assembly_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        this->__input_assembly_state_info__.pNext = nullptr;
        this->__input_assembly_state_info__.flags = 0;
        this->__input_assembly_state_info__.primitiveRestartEnable = VK_FALSE;
        this->__input_assembly_state_info__.topology = __topology__;

    }

    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_multisample_state__(
        __MSAA_SETTINGS__ __msaa__
    )   {
        this->__multisample_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        this->__multisample_state_info__.pNext = nullptr;
        this->__multisample_state_info__.flags = 0;
        this->__multisample_state_info__.sampleShadingEnable = VK_TRUE;
        this->__multisample_state_info__.minSampleShading = 1.0f;
        this->__multisample_state_info__.alphaToCoverageEnable = VK_TRUE;
        this->__multisample_state_info__.alphaToOneEnable = VK_FALSE;
        
        if(__msaa__ == __NO_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_1_BIT;
        }
        else if(__msaa__ == __2x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_2_BIT;
        }
        else if(__msaa__ == __4x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_4_BIT;
        }
        else if(__msaa__ == __8x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_8_BIT;
        }
        else if(__msaa__ == __16x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_16_BIT;
        }
        else if(__msaa__ == __32x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_32_BIT;
        }
        else if(__msaa__ == __64x_MSAA__) { 
            this->__multisample_state_info__.rasterizationSamples = 
                VK_SAMPLE_COUNT_64_BIT;
        }

        VkSampleMask __mask__ = 0xF;
        
        this->__multisample_state_info__.pSampleMask = &__mask__;

    }

    std::vector<VkVertexInputAttributeDescription> __GRAPHICS_PIPELINE_COMPONENTS__::__init_attributes__()    {
        return {
            {
                __VERTEX_BINDING__, 
                0, 
                VK_FORMAT_R32G32B32_SFLOAT, 
                offsetof(__VERTEX__, __position__)
            },
            {
                __VERTEX_BINDING__, 
                0, 
                VK_FORMAT_R32G32_SFLOAT, 
                offsetof(__VERTEX__, __uv_cords__)
            },
            {
                __VERTEX_BINDING__, 
                2, 
                VK_FORMAT_R32G32B32_SFLOAT, 
                offsetof(__VERTEX__, __normal__)
            }
            
        };

    }

    std::vector<VkVertexInputBindingDescription> __GRAPHICS_PIPELINE_COMPONENTS__::__init_bindings__()   {
        return  {
            {
                __VERTEX_BINDING__,
                sizeof(__VERTEX__),
                VK_VERTEX_INPUT_RATE_VERTEX
            }
        };

    }


    void __GRAPHICS_PIPELINE_COMPONENTS__::__create_vertex_input_state__()  {
        std::vector<VkVertexInputAttributeDescription> __attributes__ = __init_attributes__();
        std::vector<VkVertexInputBindingDescription> __bindings__ = __init_bindings__();
        
        this->__vertex_input_state_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        this->__vertex_input_state_info__.pNext = nullptr;
        this->__vertex_input_state_info__.flags = 0;
        this->__vertex_input_state_info__.pVertexAttributeDescriptions = __attributes__.data();
        this->__vertex_input_state_info__.pVertexBindingDescriptions = __bindings__.data();
        this->__vertex_input_state_info__.vertexAttributeDescriptionCount = static_cast<uint32_t>(__attributes__.size());
        this->__vertex_input_state_info__.vertexBindingDescriptionCount = static_cast<uint32_t>(__bindings__.size());

    }

};