#include "tecma_engine_shaders_manager.hpp"

namespace TecmaEngine   {
    TecmaShadersManager::TecmaShadersManager(
        const VkDevice &Device,
        const std::string &PipelineShadersDirectoryPath
    )   {
        LoadPipelineShaders(
            Device,
            PipelineShadersDirectoryPath
        );

    }

    const std::vector<VkPipelineShaderStageCreateInfo> &TecmaShadersManager::GetPipelineShaders() const { return ShadersInfo; }

    void TecmaShadersManager::CleanShadersManagerClass(
        const VkDevice &Device
    )    {
        vkDeviceWaitIdle(
            Device
        );

        for(auto& ShaderModule : ShadersModules)    
            vkDestroyShaderModule(
                Device,
                ShaderModule,
                nullptr
            );

    }

    const std::vector<uint32_t> TecmaShadersManager::ReadPipelineShaderFile(
        const std::string &Path
    )   {
        FILE* File = fopen(Path.c_str(), "rb");
        if (!File) {
            throw std::runtime_error("Failed to open file");
        }
        
        fseek(File, 0, SEEK_END);
        long FileSize = ftell(File);
        rewind(File);
    
        if (FileSize % 4 != 0) {
            fclose(File);
            throw std::runtime_error("SPIR-V file size must be a multiple of 4");
        }
    
        size_t Count = FileSize / 4;
        std::vector<uint32_t> ShaderBuffer(Count);
    
        size_t ContentRead = fread(ShaderBuffer.data(), sizeof(uint32_t), Count, File);
        fclose(File);
    
        if (ContentRead != Count) {
            throw std::runtime_error("Failed to read complete shader file");
        }

        return ShaderBuffer;

    }

    void TecmaShadersManager::LoadPipelineShaders(
        const VkDevice &Device,
        const std::string &PipelineShadersDirectoryPath
    )   {

        if(!std::filesystem::exists(PipelineShadersDirectoryPath))
            throw std::runtime_error("Provided path does not exists!");

        for(auto& FileName : std::filesystem::directory_iterator(PipelineShadersDirectoryPath))   {
            if(
                FileName.is_regular_file() && 
                FileName.path().filename().string().find(TMA_ENGINE_GLSL_VERT_SPV_EXT) != std::string::npos ||
                FileName.path().filename().string().find(TMA_ENGINE_GLSL_FRAG_SPV_EXT) != std::string::npos ||
                FileName.path().filename().string().find(TMA_ENGINE_GLSL_COMP_SPV_EXT) != std::string::npos
            )
                ShaderNames.push_back(FileName.path().filename().string());

        }

        if(ShaderNames.size() == 0)
            throw std::runtime_error("Failed to load shaders!");

        ShadersModules.resize(ShaderNames.size());

        int Index = 0;

        for(auto& ShaderName : ShaderNames) {
            std::vector<uint32_t> ShaderContent = ReadPipelineShaderFile(
                PipelineShadersDirectoryPath + "/" + ShaderName
            );

            VkShaderModuleCreateInfo Info{};

            Info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            Info.pNext = nullptr;
            Info.flags = 0;
            Info.pCode = ShaderContent.data();
            Info.codeSize = ShaderContent.size() * sizeof(uint32_t);;

            if(
                vkCreateShaderModule(
                    Device,
                    &Info,
                    nullptr,
                    &ShadersModules[Index]
                )
                != 
                VK_SUCCESS
            ) throw std::runtime_error("Failed to create VkShaderModule!");

            VkShaderStageFlagBits Stage;

            if(
                ShaderName.find(TMA_ENGINE_GLSL_VERT_SPV_EXT) != std::string::npos
            )   {
                ShaderName = ShaderName.substr(0, ShaderName.find_first_of('.'));
                Stage = VK_SHADER_STAGE_VERTEX_BIT;

                ShadersInfo.emplace_back(
                    VkPipelineShaderStageCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .stage = Stage,
                        .module = ShadersModules[Index],
                        .pName = ShaderName.c_str(),
                        .pSpecializationInfo = nullptr
                    }

                );

                std::cout << "Shader from: " << PipelineShadersDirectoryPath + "/" + ShaderName + TMA_ENGINE_GLSL_VERT_SPV_EXT << " loaded with success." << std::endl;

                Index++;
            
            }
            else if(
                ShaderName.find(TMA_ENGINE_GLSL_FRAG_SPV_EXT) != std::string::npos
            )   {
                ShaderName = ShaderName.substr(0, ShaderName.find_first_of('.'));
                Stage = VK_SHADER_STAGE_FRAGMENT_BIT;

                ShadersInfo.emplace_back(
                    VkPipelineShaderStageCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .stage = Stage,
                        .module = ShadersModules[Index],
                        .pName = ShaderName.c_str(),
                        .pSpecializationInfo = nullptr
                    }

                );

                std::cout << "Shader from: " << PipelineShadersDirectoryPath + "/" + ShaderName + TMA_ENGINE_GLSL_FRAG_SPV_EXT << " loaded with success." << std::endl;

                Index++;
            
            }
            else if(
                ShaderName.find(TMA_ENGINE_GLSL_COMP_SPV_EXT) != std::string::npos
            )   {
                ShaderName = ShaderName.substr(0, ShaderName.find_first_of('.'));
                Stage = VK_SHADER_STAGE_COMPUTE_BIT;

                ShadersInfo.emplace_back(
                    VkPipelineShaderStageCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .stage = Stage,
                        .module = ShadersModules[Index],
                        .pName = ShaderName.c_str(),
                        .pSpecializationInfo = nullptr
                    }

                );

                std::cout << "Shader from: " << PipelineShadersDirectoryPath + "/" + ShaderName + TMA_ENGINE_GLSL_COMP_SPV_EXT << " loaded with success." << std::endl;

                Index++;

            }
            else
                throw std::runtime_error("Failed to identify shader!");

        }

    }

};