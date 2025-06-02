#include "tecma_engine_pipeline.hpp"

namespace TecmaEngine   {
    TecmaPipeline::TecmaPipeline(
        const VkDevice &Device,
        const VkRenderPass &RenderPass,
        const TecmaGraphicsSettings &GraphicsSettings,
        const VkPhysicalDeviceProperties &PhysicalDeviceProperties,
        const TecmaVkPipelineTypeFlags PipelineTypeFlag,
        const std::string &PipelineShaderDirectoryPath
    )   :
        PipelineShadersManager(
            Device,
            PipelineShaderDirectoryPath
        ),
        PipelineSupport(
            Device,
            GraphicsSettings, 
            PhysicalDeviceProperties,
            PipelineTypeFlag
        )
    {
        if(PipelineTypeFlag == TecmaVkGraphicsPipeline)
            PipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        else if(PipelineTypeFlag == TecmaVkComputePipeline)
            PipelineBindPoint = VK_PIPELINE_BIND_POINT_COMPUTE;
        else if(PipelineTypeFlag == TecmaVkRayTracingPipeline)
            PipelineBindPoint = VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR;
        else
            throw std::runtime_error("Provided type of pipeline is invalid!");

        CreatePipelineCache(
            Device
        );
        CreatePipelineLayout(
            Device
        );
        CreatePipeline(
            Device,
            RenderPass,
            PipelineSupport,
            PipelineTypeFlag
        );

        std::cout << "Created TecmaPipeline class with success." << std::endl;

    }

    const VkPipelineCache &TecmaPipeline::GetPipelineCache() const { return PipelineCache; }
    const VkPipelineLayout &TecmaPipeline::GetPipelineLayout() const { return PipelineLayout; }
    const VkPipeline &TecmaPipeline::GetPipeline() const { return Pipeline; }
    TecmaVkPipelineSupport &TecmaPipeline::GetPipelineSupport() { return PipelineSupport; }

    void TecmaPipeline::BindPipeline(
        const VkCommandBuffer &Commandbuffer
    )   {
        vkCmdBindPipeline(
            Commandbuffer,
            PipelineBindPoint,
            Pipeline
        );

    }
    
    void TecmaPipeline::BindDescriptorSets(
        const VkCommandBuffer &Commandbuffer
    )   {
        vkCmdBindDescriptorSets(
            Commandbuffer,
            PipelineBindPoint,
            PipelineLayout,
            0,
            static_cast<uint32_t>(PipelineSupport.GetDescriptorSets().size()),
            PipelineSupport.GetDescriptorSets().data(),
            0,
            nullptr
        );

    }

    void TecmaPipeline::CleanTecmaPipeline(
        const VkDevice &Device
    )   {
        vkDestroyPipelineCache(
            Device,
            PipelineCache,
            nullptr
        );

        vkDestroyPipelineLayout(
            Device,
            PipelineLayout,
            nullptr
        );

        vkDestroyPipeline(
            Device,
            Pipeline,
            nullptr
        );

        PipelineSupport.CleanVkPipelineSupportStruct(
            Device
        );

        PipelineShadersManager.CleanShadersManagerClass(
            Device
        );

        std::cout << "Destroyed TecmaPipeline class with success." << std::endl;

    }

    void TecmaPipeline::CreatePipelineCache(
        const VkDevice &Device
    )   {
        VkPipelineCacheCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.initialDataSize = 0;
        Info.pInitialData = nullptr;

        if(
            vkCreatePipelineCache(
                Device,
                &Info,
                nullptr,
                &PipelineCache
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkPipelineCache!");

    }

    void TecmaPipeline::CreatePipelineLayout(
        const VkDevice &Device
    )   {
        VkPipelineLayoutCreateInfo Info{};

        Info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.pushConstantRangeCount = static_cast<uint32_t>(PipelineSupport.GetPushConstantsRanges().size());
        Info.pPushConstantRanges = PipelineSupport.GetPushConstantsRanges().data();
        Info.setLayoutCount = static_cast<uint32_t>(PipelineSupport.GetDescriptorSetsLayouts().size());
        Info.pSetLayouts = PipelineSupport.GetDescriptorSetsLayouts().data();

        if(
            vkCreatePipelineLayout(
                Device,
                &Info,
                nullptr,
                &PipelineLayout
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkPipelineLayout!");

    }

    void TecmaPipeline::CreatePipeline(
        const VkDevice &Device,
        const VkRenderPass &RenderPass,
        const TecmaVkPipelineSupport &PipelineSupport,
        const TecmaVkPipelineTypeFlags PipelineTypeFlag
    )   {
        if(PipelineTypeFlag == TecmaVkGraphicsPipeline) {
            VkGraphicsPipelineCreateInfo Info{};

            // global part

            Info.sType = PipelineSupport.GetPipelineStructureType();
            Info.pNext = PipelineSupport.GetPipelinePointerNext();
            Info.flags = PipelineSupport.GetPipelineFlags();
            Info.basePipelineIndex = PipelineSupport.GetPipelineBaseIndex();
            Info.basePipelineHandle = PipelineSupport.GetPipelineHandle();
            Info.layout = PipelineLayout;
            Info.pDynamicState = &PipelineSupport.GetPipelineDynamicState();
            Info.stageCount = static_cast<uint32_t>(PipelineShadersManager.GetPipelineShaders().size());
            Info.pStages = PipelineShadersManager.GetPipelineShaders().data();

            // graphics restricted part

            Info.renderPass = RenderPass;
            Info.subpass = PipelineSupport.GetPipelineSubpass();
            Info.pColorBlendState = &PipelineSupport.GetPipelineColorBlendState();
            Info.pDepthStencilState = &PipelineSupport.GetPipelineDepthStencilState();
            Info.pInputAssemblyState = &PipelineSupport.GetPipelineInputAssemblyState();
            Info.pMultisampleState = &PipelineSupport.GetPipelineMultisampleState();
            Info.pRasterizationState = &PipelineSupport.GetPipelineRasterizationState();
            Info.pTessellationState = &PipelineSupport.GetPipelineTessellationState();
            Info.pVertexInputState = &PipelineSupport.GetPipelineVertexInputState();
            Info.pViewportState = &PipelineSupport.GetPipelineViewportState();

            if(
                vkCreateGraphicsPipelines(
                    Device,
                    PipelineCache,
                    1,
                    &Info,
                    nullptr,
                    &Pipeline
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkPipeline!");

        }
        else if(PipelineTypeFlag == TecmaVkComputePipeline) {
            VkComputePipelineCreateInfo Info{};

            // global part

            Info.sType = PipelineSupport.GetPipelineStructureType();
            Info.pNext = PipelineSupport.GetPipelinePointerNext();
            Info.flags = PipelineSupport.GetPipelineFlags();
            Info.basePipelineIndex = PipelineSupport.GetPipelineBaseIndex();
            Info.basePipelineHandle = PipelineSupport.GetPipelineHandle();
            Info.layout = PipelineLayout;
            Info.stage = *PipelineShadersManager.GetPipelineShaders().data();
            
            if(
                vkCreateComputePipelines(
                    Device,
                    PipelineCache,
                    1,
                    &Info,
                    nullptr,
                    &Pipeline
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create compute VkPipeline!");

        }
        else if(PipelineTypeFlag == TecmaVkRayTracingPipeline && vkCreateRayTracingPipelinesKHR != nullptr) {
            VkRayTracingPipelineCreateInfoKHR Info{};

            // global part

            Info.sType = PipelineSupport.GetPipelineStructureType();
            Info.pNext = PipelineSupport.GetPipelinePointerNext();
            Info.flags = PipelineSupport.GetPipelineFlags();
            Info.basePipelineIndex = PipelineSupport.GetPipelineBaseIndex();
            Info.basePipelineHandle = PipelineSupport.GetPipelineHandle();
            Info.layout = PipelineLayout;
            Info.stageCount = static_cast<uint32_t>(PipelineShadersManager.GetPipelineShaders().size());
            Info.pStages = PipelineShadersManager.GetPipelineShaders().data();
            Info.pDynamicState = &PipelineSupport.GetPipelineDynamicState();

            // raytracing restricted part

            Info.maxPipelineRayRecursionDepth = PipelineSupport.GetRaytracingPipelineRayBounces();
            Info.pLibraryInterface = &PipelineSupport.GetRaytracingPipelineInterface();
            Info.pLibraryInfo = &PipelineSupport.GetRaytracingPipelineLibrary();
            Info.pGroups = PipelineSupport.GetRaytracingPipelineGroups().data();
            Info.groupCount = static_cast<uint32_t>(PipelineSupport.GetRaytracingPipelineGroups().size());
            
            if(
                vkCreateRayTracingPipelinesKHR(
                    Device,
                    PipelineSupport.GetRaytracingPipelineDeferredOperation(),
                    PipelineCache,
                    1,
                    &Info,
                    nullptr,
                    &Pipeline
                )
                !=
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create raytracing VkPipeline!");

        }

    }

}