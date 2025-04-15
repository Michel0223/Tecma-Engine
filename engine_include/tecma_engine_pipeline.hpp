#ifndef TECMA_ENGINE_PIPELINE_HPP
#define TECMA_ENGINE_PIPELINE_HPP

#include "tecma_engine_shaders.hpp"

namespace tecma_engine   {
    struct uniform_buffer   {
        glm::mat4 model;
        glm::mat4 view;
        glm::mat4 projection;

    };

    struct vertex   {
        glm::vec3 position;
        glm::vec3 color;

    };

    class tecma_engine_pipeline    {
        public: 
            tecma_engine_pipeline(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, const std::string &vert_path, const std::string &frag_path);

            void clean_pipeline_class(std::unique_ptr<tecma_engine_device> &_device);

            const VkDescriptorSetLayout &get_descriptor_set_layout(uint32_t index) const;
            const VkPipelineCache &get_pipeline_cache() const;
            const VkPipelineLayout &get_pipeline_layout() const;
            const VkDescriptorPool &get_descriptor_pool() const;
            const VkDescriptorSet &get_descriptor_set(uint32_t index) const;
            const VkPipeline &get_pipeline() const;

            void bind_pipeline(VkCommandBuffer &command_buffer);
            void bind_descriptor_set(VkCommandBuffer &command_buffer, uint32_t index);
            void update_descriptor_set(std::unique_ptr<tecma_engine_device> &_device, const VkBuffer &camera_buffer, uint32_t index);

        private:
            std::vector<VkDescriptorSetLayout> _descriptor_set_layouts;
            VkDescriptorPool _descriptor_pool;
            std::vector<VkDescriptorSet> _descriptor_sets;
            VkPipelineCache _pipeline_cache;
            VkPipelineLayout _pipeline_layout;
            VkPipeline _pipeline;

            std::unique_ptr<tecma_engine_shaders> _shaders = nullptr;

            void create_descriptor_set_layout(std::unique_ptr<tecma_engine_device> &_device);
            void create_pipeline_cache(std::unique_ptr<tecma_engine_device> &_device);
            void create_pipeline_layout(std::unique_ptr<tecma_engine_device> &_device);
            void create_descriptor_pool(std::unique_ptr<tecma_engine_device> &_device);
            void allocate_descriptor_sets(std::unique_ptr<tecma_engine_device> &_device);
            void create_pipeline(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain);

    };

};

#endif