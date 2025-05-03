#include "tecma_pipeline.hpp"

namespace __TECMA__ {
    __PIPELINE__::__PIPELINE__(
        const VkDevice &__device__,
        __PIPELINE_TYPE_FLAGS__ __type_flag__,
        __PIPELINE_SUPPORT__ __support__,
        const VkRenderPass &__render_pass__
    )    {
        __create_descriptor_sets_layouts__(__device__);
        __create_descriptor_pool__(__device__, __support__);
        __allocate_descriptor_sets__(__device__);
        __create_pipeline_cache__(__device__, __support__);
        __create_pipeline_layout__(__device__, __support__);
        
        if(__type_flag__ == __GRAPHICS__)
            __create_graphics_pipeline__(__device__, __render_pass__);
        else if(__type_flag__ == __COMPUTE__)
            __create_compute_pipeline__(__device__);
        else if(__type_flag__ == __RAY_TRACING__)
            __create_ray_tracing_pipeline__(__device__);

    }

    __PIPELINE__::~__PIPELINE__()   {

    }

    void __PIPELINE__::__create_descriptor_sets_layouts__(
        const VkDevice &__device__
    ) {
        VkDescriptorSetLayoutCreateInfo __layout_info__{};

        __descriptor_sets_layouts__.resize(__MAX_FRAMES_IN_FLIGHT__);

        __layout_info__.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        __layout_info__.pNext = nullptr;
        __layout_info__.flags = 0;
        
    }

    void __PIPELINE__::__create_descriptor_pool__(
        const VkDevice &__device__,
        __PIPELINE_SUPPORT__ __support__
    ) {
        VkDescriptorPoolCreateInfo __pool_info__{};

        __descriptor_sets__.resize(__MAX_FRAMES_IN_FLIGHT__);

        __pool_info__.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        __pool_info__.pNext = nullptr;
        __pool_info__.flags = 0;
        __pool_info__.pPoolSizes = __support__.__pool_sizes__.data();
        __pool_info__.poolSizeCount = static_cast<uint32_t>(__support__.__pool_sizes__.size());
        __pool_info__.maxSets = static_cast<uint32_t>(__descriptor_sets__.size());

        __vulkan_status_messenger__(
            vkCreateDescriptorPool(__device__, &__pool_info__, nullptr, &__descriptor_pool__),
            VK_OBJECT_TYPE_DESCRIPTOR_POOL,
            __descriptor_pool__,
            __CREATE__
        );

    }

    void __PIPELINE__::__allocate_descriptor_sets__(
        const VkDevice &__device__
    ) {
        VkDescriptorSetAllocateInfo __alloc_info__{};

        __alloc_info__.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        __alloc_info__.pNext = nullptr;
        __alloc_info__.descriptorPool = __descriptor_pool__;
        __alloc_info__.pSetLayouts = __descriptor_sets_layouts__.data();
        __alloc_info__.descriptorSetCount = static_cast<uint32_t>(__descriptor_sets_layouts__.size());

        __vulkan_status_messenger__(
            vkAllocateDescriptorSets(__device__, &__alloc_info__, __descriptor_sets__.data()),
            VK_OBJECT_TYPE_DESCRIPTOR_SET,
            __descriptor_sets__.data(),
            __ALLOCATE__
        );

    }

    void __PIPELINE__::__create_pipeline_cache__(
        const VkDevice &__device__,
        __PIPELINE_SUPPORT__ __support__
    ) {
        VkPipelineCacheCreateInfo __cache_info__{};

        __cache_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
        __cache_info__.pNext = nullptr;
        __cache_info__.flags = 0;
        __cache_info__.pInitialData = __support__.__cache_initial_data__;
        __cache_info__.initialDataSize = __support__.__cache_initial_size__;

        __vulkan_status_messenger__(
            vkCreatePipelineCache(__device__, &__cache_info__, nullptr, &__pipeline_cache__),
            VK_OBJECT_TYPE_PIPELINE_CACHE,
            __pipeline_cache__,
            __CREATE__
        );

    }

    void __PIPELINE__::__create_pipeline_layout__(
        const VkDevice &__device__,
        __PIPELINE_SUPPORT__ __support__
    ) {
        VkPipelineLayoutCreateInfo __layout_info__{};

        __layout_info__.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        __layout_info__.pNext = nullptr;
        __layout_info__.flags = 0;
        __layout_info__.pPushConstantRanges = __support__.__ranges__.data();
        __layout_info__.pushConstantRangeCount = static_cast<uint32_t>(__support__.__ranges__.size());
        __layout_info__.pSetLayouts = __descriptor_sets_layouts__.data();
        __layout_info__.setLayoutCount = static_cast<uint32_t>(__descriptor_sets_layouts__.size());

        __vulkan_status_messenger__(
            vkCreatePipelineLayout(__device__, &__layout_info__, nullptr, &__pipeline_layout__),
            VK_OBJECT_TYPE_PIPELINE_LAYOUT,
            __pipeline_layout__,
            __CREATE__
        );

    }

    void __PIPELINE__::__create_graphics_pipeline__(
        const VkDevice &__device__,
        const VkRenderPass &__render_pass__
    ) {
        
        VkGraphicsPipelineCreateInfo __info__{};
        __GRAPHICS_PIPELINE_COMPONENTS__ __comp__;
        
        __comp__.__init_components__(
            VK_NULL_HANDLE,
            -1,
            0,
            __DEFAULT__,
            __STENCIL_AND_DEPTH_ENABLED__,
            {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR},
            VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            __NO_MSAA__
        );

        __info__.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        __info__.pNext = __comp__.__p_next__;
        __info__.flags = __comp__.__flags__;
        __info__.renderPass = __render_pass__;
        __info__.subpass = __comp__.__subpass__;
        __info__.layout = __pipeline_layout__;
        __info__.basePipelineHandle = __comp__.__base_pipeline_handle__;
        __info__.basePipelineIndex = __comp__.__base_pipeline_index__;
        __info__.pColorBlendState = &__comp__.__color_blend_state_info__;
        __info__.pDepthStencilState = &__comp__.__depth_stencil_state_info__;
        __info__.pDynamicState = &__comp__.__dynamic_state_info__;
        __info__.pInputAssemblyState = &__comp__.__input_assembly_state_info__;
        __info__.pMultisampleState = &__comp__.__multisample_state_info__;
        __info__.pRasterizationState = &__comp__.__rasterization_state_info__;
        __info__.pTessellationState = &__comp__.__tessellation_state_info__;
        __info__.pVertexInputState = &__comp__.__vertex_input_state_info__;
        __info__.pViewportState = &__comp__.__viewport_state_info__; 

        __vulkan_status_messenger__(
            vkCreateGraphicsPipelines(__device__, __pipeline_cache__, 1, &__info__, nullptr, &__pipeline__),
            VK_OBJECT_TYPE_PIPELINE,
            __pipeline__,
            __CREATE__
        );

    }

    void __PIPELINE__::__create_compute_pipeline__(
        const VkDevice &__device__
    ) {

    }

    void __PIPELINE__::__create_ray_tracing_pipeline__(
        const VkDevice &__device__
    ) {

    }

};