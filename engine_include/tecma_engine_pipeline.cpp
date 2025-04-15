#include "tecma_engine_pipeline.hpp"

namespace tecma_engine   {
    tecma_engine_pipeline::tecma_engine_pipeline(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, const std::string &vert_path, const std::string &frag_path)    {
        _shaders = std::make_unique<tecma_engine_shaders>(_device, vert_path, frag_path);

        _descriptor_sets.resize(tecma_engine_swapchain::MAX_FRAME_IN_FLIGHT);

        create_descriptor_set_layout(_device);
        create_descriptor_pool(_device);
        allocate_descriptor_sets(_device);
        create_pipeline_cache(_device);
        create_pipeline_layout(_device);
        create_pipeline(_device, _swapchain);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_PIPELINE);

    }

    void tecma_engine_pipeline::clean_pipeline_class(std::unique_ptr<tecma_engine_device> &_device)    {
        vkDestroyPipeline(_device->get_device(), _pipeline, nullptr);
        vkDestroyPipelineLayout(_device->get_device(), _pipeline_layout, nullptr);
        vkDestroyPipelineCache(_device->get_device(), _pipeline_cache, nullptr);
        _shaders->clean_shaders_class(_device);

        for(auto &layout : _descriptor_set_layouts)
            vkDestroyDescriptorSetLayout(_device->get_device(), layout, nullptr);
        
        for(auto &set : _descriptor_sets)
            vkFreeDescriptorSets(_device->get_device(), _descriptor_pool, 1, &set);
        
        vkDestroyDescriptorPool(_device->get_device(), _descriptor_pool, nullptr);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_PIPELINE);

    }

    const VkDescriptorSetLayout &tecma_engine_pipeline::get_descriptor_set_layout(uint32_t index) const { return _descriptor_set_layouts[index]; }
    const VkPipelineCache &tecma_engine_pipeline::get_pipeline_cache() const { return _pipeline_cache; }
    const VkPipelineLayout &tecma_engine_pipeline::get_pipeline_layout() const { return _pipeline_layout; }
    const VkDescriptorPool &tecma_engine_pipeline::get_descriptor_pool() const { return _descriptor_pool; }
    const VkDescriptorSet &tecma_engine_pipeline::get_descriptor_set(uint32_t index) const { return _descriptor_sets[index]; }
    const VkPipeline &tecma_engine_pipeline::get_pipeline() const { return _pipeline; }

    void tecma_engine_pipeline::bind_pipeline(VkCommandBuffer &command_buffer) {
        vkCmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, _pipeline);
    }

    void tecma_engine_pipeline::bind_descriptor_set(VkCommandBuffer &command_buffer, uint32_t index)   {
        vkCmdBindDescriptorSets(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, _pipeline_layout, 0, 1, &_descriptor_sets[index], 0, nullptr);

    }

    void tecma_engine_pipeline::create_descriptor_set_layout(std::unique_ptr<tecma_engine_device> &_device)  {
        VkDescriptorSetLayoutCreateInfo _descriptor_set_layout_info{};
        VkDescriptorSetLayoutBinding binding{};

        _descriptor_set_layouts.resize(tecma_engine_swapchain::MAX_FRAME_IN_FLIGHT);

        binding.binding = 0;  
        binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;  
        binding.descriptorCount = 1;  
        binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;  
        binding.pImmutableSamplers = nullptr; 

        _descriptor_set_layout_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        _descriptor_set_layout_info.pNext = nullptr;
        _descriptor_set_layout_info.flags = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT;
        _descriptor_set_layout_info.pBindings = &binding;
        _descriptor_set_layout_info.bindingCount = 1;

        for(auto &layout : _descriptor_set_layouts)
            tecma_engine_status_messenger::vulkan_component_status(layout, vkCreateDescriptorSetLayout(_device->get_device(), &_descriptor_set_layout_info, nullptr, &layout), VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }
    
    void tecma_engine_pipeline::create_pipeline_cache(std::unique_ptr<tecma_engine_device> &_device)  {
        VkPipelineCacheCreateInfo _pipeline_cache_info{};

        _pipeline_cache_info.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
        _pipeline_cache_info.pNext = nullptr;
        _pipeline_cache_info.flags = 0;
        _pipeline_cache_info.pInitialData = nullptr;
        _pipeline_cache_info.initialDataSize = 0;

        tecma_engine_status_messenger::vulkan_component_status(_pipeline_cache, vkCreatePipelineCache(_device->get_device(), &_pipeline_cache_info, nullptr, &_pipeline_cache), VK_OBJECT_TYPE_PIPELINE_CACHE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }
    
    void tecma_engine_pipeline::create_pipeline_layout(std::unique_ptr<tecma_engine_device> &_device) {
        VkPipelineLayoutCreateInfo _pipeline_layout_info{};

        _pipeline_layout_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        _pipeline_layout_info.pNext = nullptr;
        _pipeline_layout_info.flags = 0;
        _pipeline_layout_info.pSetLayouts = _descriptor_set_layouts.data();
        _pipeline_layout_info.setLayoutCount = static_cast<uint32_t>(_descriptor_set_layouts.size());
        _pipeline_layout_info.pPushConstantRanges = nullptr;
        _pipeline_layout_info.pushConstantRangeCount = 0;

        tecma_engine_status_messenger::vulkan_component_status(_pipeline_layout, vkCreatePipelineLayout(_device->get_device(), &_pipeline_layout_info, nullptr, &_pipeline_layout), VK_OBJECT_TYPE_PIPELINE_LAYOUT, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }
    
    void tecma_engine_pipeline::create_descriptor_pool(std::unique_ptr<tecma_engine_device> &_device) {
        VkDescriptorPoolCreateInfo _descriptor_pool_info{};
        VkDescriptorPoolSize pool_sizes[_descriptor_sets.size()];

        for(int i = 0; i < _descriptor_sets.size(); i++)    {
            pool_sizes[i].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            pool_sizes[i].descriptorCount = 1;

        }

        _descriptor_pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        _descriptor_pool_info.pNext = nullptr;
        _descriptor_pool_info.flags = 0;//VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT;
        _descriptor_pool_info.maxSets = _descriptor_sets.size();
        _descriptor_pool_info.poolSizeCount = _descriptor_sets.size();
        _descriptor_pool_info.pPoolSizes = pool_sizes;


/*

g++ -o app 
/home/michel0223/Pulpit/Tecma\ Engine/build/app.cpp 
/home/michel0223/Pulpit/Tecma\ Engine/engine_include/*.cpp 
-I/usr/include/glfw3 
-I/usr/include/vulkan 
-I/home/michel0223/Pulpit/Tecma\ Engine/engine_include 
-L/usr/lib 
-L/usr/lib/x86_64-linux-gnu -lglfw -lGL -lGLU -lvulkan -lX11 -lXrandr -lXi -lm

*/

        tecma_engine_status_messenger::vulkan_component_status(_descriptor_pool, vkCreateDescriptorPool(_device->get_device(), &_descriptor_pool_info, nullptr, &_descriptor_pool), VK_OBJECT_TYPE_DESCRIPTOR_POOL, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }
    
    void tecma_engine_pipeline::allocate_descriptor_sets(std::unique_ptr<tecma_engine_device> &_device)    {
        VkDescriptorSetAllocateInfo alloc_info{};
  
        alloc_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        alloc_info.pNext = nullptr;
        alloc_info.descriptorPool = _descriptor_pool;
        alloc_info.descriptorSetCount = static_cast<uint32_t>(_descriptor_set_layouts.size());
        alloc_info.pSetLayouts = _descriptor_set_layouts.data();

        tecma_engine_status_messenger::vulkan_component_status(_descriptor_sets.data(), vkAllocateDescriptorSets(_device->get_device(), &alloc_info, _descriptor_sets.data()), VK_OBJECT_TYPE_DESCRIPTOR_SET, tecma_engine_status_messenger::VK_FUNCTION_MODE_ALLOCATE);

    }

    void tecma_engine_pipeline::update_descriptor_set(std::unique_ptr<tecma_engine_device> &_device, const VkBuffer &camera_buffer, uint32_t index)  {
        VkWriteDescriptorSet write_descriptor_set;
        VkDescriptorBufferInfo uniform_buffer_info{};
        
        uniform_buffer_info.buffer = camera_buffer;
        uniform_buffer_info.offset = 0;
        uniform_buffer_info.range = sizeof(uniform_buffer);

        write_descriptor_set.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write_descriptor_set.pNext = nullptr;
        write_descriptor_set.dstBinding = 0;
        write_descriptor_set.dstSet = _descriptor_sets[index];
        write_descriptor_set.dstArrayElement = 0;
        write_descriptor_set.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        write_descriptor_set.descriptorCount = 1;
        write_descriptor_set.pBufferInfo = &uniform_buffer_info;

        vkUpdateDescriptorSets(_device->get_device(), 1, &write_descriptor_set, 0, nullptr);
    
    }
    
    void tecma_engine_pipeline::create_pipeline(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain)    {
        VkGraphicsPipelineCreateInfo _pipeline_info{};
        VkPipelineDynamicStateCreateInfo dynamic_state_create_info{};
        VkVertexInputAttributeDescription attribute_description[2];
        VkVertexInputBindingDescription binding_description{};
        VkPipelineVertexInputStateCreateInfo vertex_input_info{};
        VkPipelineInputAssemblyStateCreateInfo input_assembly{};
        VkPipelineViewportStateCreateInfo viewport_state{};
        VkPipelineRasterizationStateCreateInfo rasterizer{};
        VkPipelineMultisampleStateCreateInfo multisampling{};
        VkPipelineColorBlendAttachmentState color_blend_attachment{};
        VkPipelineColorBlendStateCreateInfo color_blending{};
        VkPipelineDepthStencilStateCreateInfo depth_stencil_state{};
        VkPipelineTessellationStateCreateInfo tessellation{};

        _pipeline_info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        _pipeline_info.pNext = nullptr;
        _pipeline_info.flags = 0;
        _pipeline_info.layout = _pipeline_layout;
        _pipeline_info.renderPass = _swapchain->get_renderpass();
        _pipeline_info.basePipelineHandle = nullptr;
        _pipeline_info.basePipelineIndex = 0;

        std::vector<VkDynamicState> dynamic_states = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};

        dynamic_state_create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        dynamic_state_create_info.pNext = nullptr;
        dynamic_state_create_info.flags = 0;
        dynamic_state_create_info.dynamicStateCount = static_cast<uint32_t>(dynamic_states.size());
        dynamic_state_create_info.pDynamicStates = dynamic_states.data();
        
        _pipeline_info.pDynamicState = &dynamic_state_create_info;

        attribute_description[0].location = 0;
        attribute_description[0].binding = 0;
        attribute_description[0].format = VK_FORMAT_R32G32B32_SFLOAT;
        attribute_description[0].offset = offsetof(vertex, position);

        attribute_description[1].location = 1;
        attribute_description[1].binding = 0;
        attribute_description[1].format = VK_FORMAT_R32G32B32_SFLOAT;
        attribute_description[1].offset = offsetof(vertex, color);

        binding_description.binding = 0;
        binding_description.stride = sizeof(vertex);
        binding_description.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

        vertex_input_info.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        vertex_input_info.vertexBindingDescriptionCount = 1;
        vertex_input_info.pVertexBindingDescriptions = &binding_description; 
        vertex_input_info.vertexAttributeDescriptionCount = 2;
        vertex_input_info.pVertexAttributeDescriptions = attribute_description; 

        _pipeline_info.pVertexInputState = &vertex_input_info;

        input_assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        input_assembly.pNext = nullptr;
        input_assembly.flags = 0;
        input_assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        input_assembly.primitiveRestartEnable = VK_FALSE;
        
        _pipeline_info.pInputAssemblyState = &input_assembly;

        viewport_state.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        viewport_state.pNext = nullptr;
        viewport_state.flags = 0;
        viewport_state.viewportCount = 1;
        viewport_state.scissorCount = 1;

        _pipeline_info.pViewportState = &viewport_state;

        rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rasterizer.pNext = nullptr;
        rasterizer.flags = 0;
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
        rasterizer.lineWidth = 1.0f;
        rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
        rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
        rasterizer.depthBiasEnable = VK_FALSE;
        rasterizer.depthBiasConstantFactor = 0.0f; 
        rasterizer.depthBiasClamp = 0.0f; 
        rasterizer.depthBiasSlopeFactor = 0.0f; 
        
        _pipeline_info.pRasterizationState = &rasterizer;

        multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        multisampling.minSampleShading = 1.0f;
        multisampling.pSampleMask = nullptr; 
        multisampling.alphaToCoverageEnable = VK_FALSE;
        multisampling.alphaToOneEnable = VK_FALSE; 

        _pipeline_info.pMultisampleState = &multisampling;

        color_blend_attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        color_blend_attachment.blendEnable = VK_FALSE;
        color_blend_attachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE; 
        color_blend_attachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO; 
        color_blend_attachment.colorBlendOp = VK_BLEND_OP_ADD; 
        color_blend_attachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE; 
        color_blend_attachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO; 
        color_blend_attachment.alphaBlendOp = VK_BLEND_OP_ADD; 

        color_blending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        color_blending.logicOpEnable = VK_FALSE;
        color_blending.logicOp = VK_LOGIC_OP_COPY; 
        color_blending.attachmentCount = 1;
        color_blending.pAttachments = &color_blend_attachment;
        color_blending.blendConstants[0] = 0.0f; 
        color_blending.blendConstants[1] = 0.0f; 
        color_blending.blendConstants[2] = 0.0f; 
        color_blending.blendConstants[3] = 0.0f; 

        _pipeline_info.pColorBlendState = &color_blending;
        _pipeline_info.pStages = _shaders->get_shader_stages().data();
        _pipeline_info.stageCount = static_cast<uint32_t>(_shaders->get_shader_stages().size());
        _pipeline_info.subpass = 0;

        depth_stencil_state.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        depth_stencil_state.depthTestEnable = VK_TRUE;
        depth_stencil_state.depthWriteEnable = VK_TRUE;
        depth_stencil_state.depthCompareOp = VK_COMPARE_OP_LESS;
        depth_stencil_state.depthBoundsTestEnable = VK_FALSE;
        depth_stencil_state.minDepthBounds = 0.0f; 
        depth_stencil_state.maxDepthBounds = 1.0f; 
        depth_stencil_state.stencilTestEnable = VK_FALSE;
        depth_stencil_state.front = {};
        depth_stencil_state.back = {}; 

        _pipeline_info.pDepthStencilState = &depth_stencil_state;

        tessellation.sType = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO;
        tessellation.pNext = nullptr;
        tessellation.flags = 0;
        tessellation.patchControlPoints = 3;

        _pipeline_info.pTessellationState = nullptr;//&tessellation;

        tecma_engine_status_messenger::vulkan_component_status(_pipeline, vkCreateGraphicsPipelines(_device->get_device(), _pipeline_cache, 1, &_pipeline_info, nullptr, &_pipeline), VK_OBJECT_TYPE_PIPELINE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

    }

};