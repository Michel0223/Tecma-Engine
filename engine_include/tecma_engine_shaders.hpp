#ifndef TECMA_ENGINE_SHADERS_HPP
#define TECMA_ENGINE_SHADERS_HPP

/*

#include <iostream>
#include <vulkan/vulkan.h>
#include <vector>
#include <string>
#include <filesystem>

#include "tecma_engine_swapchain.hpp"

#define VERT_EXT ".vert.spv"
#define FRAG_EXT ".frag.spv"

namespace __TECMA_ENGINE__   {
    class tecma_engine_shaders    {
        public:
            tecma_engine_shaders(std::unique_ptr<tecma_engine_device> &_device, const std::string &vert_path, const std::string &frag_path);

            void clean_shaders_class(std::unique_ptr<tecma_engine_device> &_device);

            const std::vector<VkPipelineShaderStageCreateInfo> &get_shader_stages() const;

        private:

            std::vector<VkShaderModule> vert_shaders;
            std::vector<std::string> vert_shaders_names;

            std::vector<VkShaderModule> frag_shaders;
            std::vector<std::string> frag_shaders_names;

            const std::string path_to_vert_shaders; 
            const std::string path_to_frag_shaders;

            std::vector<VkPipelineShaderStageCreateInfo> shader_stages;

            void create_shaders(std::unique_ptr<tecma_engine_device> &_device, const std::string extension);
            bool valid_path(const std::string &path, const std::string extension);

    };

};*/

#endif