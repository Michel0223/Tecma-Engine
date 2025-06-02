#ifndef TECMA_ENGINE_PIPELINE_HPP
#define TECMA_ENGINE_PIPELINE_HPP

#include "tecma_engine_shaders_manager.hpp"

namespace TecmaEngine   {
    class TecmaPipeline {
        public:
            TecmaPipeline(
                const VkDevice &Device,
                const VkRenderPass &RenderPass,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceProperties &PhysicalDeviceProperties,
                const TecmaVkPipelineTypeFlags PipelineTypeFlag,
                const std::string &PipelineShaderDirectoryPath
            );

            const VkPipelineCache &GetPipelineCache() const;
            const VkPipelineLayout &GetPipelineLayout() const;
            const VkPipeline &GetPipeline() const;
            TecmaVkPipelineSupport &GetPipelineSupport();

            void CleanTecmaPipeline(
                const VkDevice &Device
            );

            void BindPipeline(
                const VkCommandBuffer &Commandbuffer
            );

            void BindDescriptorSets(
                const VkCommandBuffer &Commandbuffer
            );

        private:
            VkPipelineCache PipelineCache;
            VkPipelineLayout PipelineLayout;
            VkPipeline Pipeline; 
            VkPipelineBindPoint PipelineBindPoint; 
            TecmaVkPipelineSupport PipelineSupport;
            TecmaShadersManager PipelineShadersManager;

            void CreatePipelineCache(
                const VkDevice &Device
            );

            void CreatePipelineLayout(
                const VkDevice &Device
            );

            void CreatePipeline(
                const VkDevice &Device,
                const VkRenderPass &RenderPass,
                const TecmaVkPipelineSupport &PipelineSupports,
                const TecmaVkPipelineTypeFlags PipelineTypeFlag
            );

    };

};

#endif