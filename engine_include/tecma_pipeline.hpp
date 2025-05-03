#ifndef TECMA_PIPELINE_HPP
#define TECMA_PIPELINE_HPP

#include "tecma_core.hpp"

namespace __TECMA__ {
    class __PIPELINE__  {
        public:
            __PIPELINE__(
                const VkDevice &__device__,
                __PIPELINE_TYPE_FLAGS__ __type_flag__,
                __PIPELINE_SUPPORT__ __support__,
                const VkRenderPass &__render_pass__
            );
            ~__PIPELINE__();

        private:
            VkDescriptorPool __descriptor_pool__;
            VkPipelineCache __pipeline_cache__;
            VkPipelineLayout __pipeline_layout__;
            VkPipeline __pipeline__;
            std::vector<VkDescriptorSet> __descriptor_sets__;
            std::vector<VkDescriptorSetLayout> __descriptor_sets_layouts__;

            void __create_descriptor_pool__(
                const VkDevice &__device__,
                __PIPELINE_SUPPORT__ __support__
            );
            
            void __create_pipeline_cache__(
                const VkDevice &__device__,
                __PIPELINE_SUPPORT__ __support__
            );
            
            void __create_pipeline_layout__(
                const VkDevice &__device__,
                __PIPELINE_SUPPORT__ __support__
            );
  
            void __create_graphics_pipeline__(
                const VkDevice &__device__,
                const VkRenderPass &__render_pass__
            );
            
            void __create_compute_pipeline__(
                const VkDevice &__device__
            );
            
            void __create_ray_tracing_pipeline__(
                const VkDevice &__device__
            );
            
            void __allocate_descriptor_sets__(
                const VkDevice &__device__
            );
            
            void __create_descriptor_sets_layouts__(
                const VkDevice &__device__
            );
            

    };

};

#endif