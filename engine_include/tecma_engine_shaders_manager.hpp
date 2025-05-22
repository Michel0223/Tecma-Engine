#ifndef TECMA_ENGINE_SHADERS_MANAGER_HPP
#define TECMA_ENGINE_SHADERS_MANAGER_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaShadersManager   {
        public:
            TecmaShadersManager(
                const VkDevice &Device,
                const std::string &PipelineShadersDirectoryPath
            );

            const std::vector<VkPipelineShaderStageCreateInfo> &GetPipelineShaders() const;

            void CleanShadersManagerClass(
                const VkDevice &Device
            );

        private:
            const std::vector<uint32_t> ReadPipelineShaderFile(
                const std::string &Path
            );
            void LoadPipelineShaders(
                const VkDevice &Device,
                const std::string &PipelineShadersDirectoryPath
            );

            std::vector<VkPipelineShaderStageCreateInfo> ShadersInfo;
            std::vector<VkShaderModule> ShadersModules;
            std::vector<std::string> ShaderNames;

    };

}

#endif