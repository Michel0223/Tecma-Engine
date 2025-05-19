#ifndef TECMA_ENGINE_PIPELINE_HPP
#define TECMA_ENGINE_PIPELINE_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaPipeline {
        public:
            TecmaPipeline(
                const VkDevice &Device,
                const VkRenderPass &RenderPass,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceProperties &PhysicalDeviceProperties,
                const TecmaVkPipelineTypeFlags PipelineTypeFlag,
                const std::string &PipelineShaderFilesPath
            );

            const VkPipelineCache &GetPipelineCache() const;
            const VkPipelineLayout &GetPipelineLayout() const;
            const VkPipeline &GetPipeline() const;

            void CleanTecmaPipeline(
                const VkDevice &Device
            );

        private:
            VkPipelineCache PipelineCache;
            VkPipelineLayout PipelineLayout;
            VkPipeline Pipeline; 
            TecmaVkPipelineSupport PipelineSupport;

            void CreatePipelineCache(
                const VkDevice &Device
            );

            void CreatePipelineLayout(
                const VkDevice &Device
            );

            void CreatePipeline(
                const VkDevice &Device,
                const TecmaVkPipelineSupport &PipelineSupports,
                const TecmaVkPipelineTypeFlags PipelineTypeFlag
            );

    };

};

#endif