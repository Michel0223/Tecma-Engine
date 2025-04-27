#include "tecma_engine_shaders.hpp"

/*

namespace __TECMA_ENGINE__   {
    tecma_engine_shaders::tecma_engine_shaders(std::unique_ptr<tecma_engine_device> &_device, const std::string &vert_path, const std::string &frag_path) : path_to_vert_shaders(vert_path), path_to_frag_shaders(frag_path)  {

        if(!valid_path(vert_path, VERT_EXT))
            throw std::runtime_error("Zla sciezka dla vertex shaderow! Podana sciezka albo kieruje do konkretnego shaderu albo do folderu nie zawierajacego ich!");
        
        if(!valid_path(frag_path, FRAG_EXT))
            throw std::runtime_error("Zla sciezka dla fragment shaderow! Podana sciezka albo kieruje do konkretnego shaderu albo do folderu nie zawierajacego ich!");
        
        vert_shaders.resize(vert_shaders_names.size());
        frag_shaders.resize(frag_shaders_names.size());

        create_shaders(_device, VERT_EXT);
        create_shaders(_device, FRAG_EXT);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_SHADERS);

    }

    const std::vector<VkPipelineShaderStageCreateInfo> &tecma_engine_shaders::get_shader_stages() const { return shader_stages; }

    void tecma_engine_shaders::clean_shaders_class(std::unique_ptr<tecma_engine_device> &_device)   {
        for(int i = 0; i < vert_shaders.size(); i++)  {
            vkDestroyShaderModule(_device->get_device(), vert_shaders[i], nullptr);

        }

        for(int i = 0; i < frag_shaders.size(); i++)  {
            vkDestroyShaderModule(_device->get_device(), frag_shaders[i], nullptr);

        }

        vert_shaders.clear();
        vert_shaders_names.clear();
        shader_stages.clear();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_SHADERS);

    }

    bool tecma_engine_shaders::valid_path(const std::string &path, const std::string extension)   { 
        bool atleast_one = false;

        for(auto& element : std::filesystem::directory_iterator(path))
            if(element.path().filename().string().substr(element.path().filename().string().length() - extension.length()) == extension)    {
                atleast_one = true;

                if(extension == VERT_EXT)
                    vert_shaders_names.push_back(element.path().filename().string().substr(0, element.path().filename().string().length() - extension.length()));
                else if(extension == FRAG_EXT)
                    frag_shaders_names.push_back(element.path().filename().string().substr(0, element.path().filename().string().length() - extension.length()));

        }

        return atleast_one;
    
    }

    void tecma_engine_shaders::create_shaders(std::unique_ptr<tecma_engine_device> &_device, const std::string extension)   {
        if(extension == VERT_EXT)   {
            std::string filepath;
            VkShaderModuleCreateInfo vert_info{};
                
            vert_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            vert_info.pNext = nullptr;
            vert_info.flags = 0;
            
            for(int i = 0; i < vert_shaders_names.size(); i++)  {
                FILE* file;
                filepath = path_to_vert_shaders + "/" + vert_shaders_names[i] + VERT_EXT;
                file = fopen(filepath.c_str(), "rb");

                if(!file)
                    throw std::runtime_error("Nie udalo otworzyc sie pliku: " + filepath);

                fseek(file, 0, SEEK_END);
                long size = std::ftell(file);
                rewind(file);

                if (size < 0) {
                    fclose(file);
                    throw std::runtime_error("Nie udalo sie uzyskac rozmiaru pliku: " + filepath);
                }
             
                std::vector<char> buffer(size);
                size_t bytes = std::fread(buffer.data(), 1, size, file);
                std::fclose(file);
                
                vert_info.pCode = reinterpret_cast<const uint32_t*>(buffer.data());
                vert_info.codeSize =  buffer.size();

                tecma_engine_status_messenger::vulkan_component_status(vert_shaders[i], vkCreateShaderModule(_device->get_device(), &vert_info, nullptr, &vert_shaders[i]), VK_OBJECT_TYPE_SHADER_MODULE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

                shader_stages.push_back(
                    VkPipelineShaderStageCreateInfo{
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                        .pNext = nullptr,
                        .flags = 0,
                        .stage = VK_SHADER_STAGE_VERTEX_BIT,
                        .module = vert_shaders[i],
                        .pName = vert_shaders_names[i].c_str(),
                        .pSpecializationInfo = nullptr              
                    }
                    
                );

            }

        }
        else if(extension == FRAG_EXT)  {
            std::string filepath;
            VkShaderModuleCreateInfo frag_info{};
                
            frag_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
            frag_info.pNext = nullptr;
            frag_info.flags = 0;
            
            for(int i = 0; i < frag_shaders_names.size(); i++)  {
                FILE* file;
                filepath = path_to_frag_shaders + "/" + frag_shaders_names[i] + FRAG_EXT;
                file = fopen(filepath.c_str(), "rb");

                if(!file)
                    throw std::runtime_error("Nie udalo otworzyc sie pliku: " + filepath);

                fseek(file, 0, SEEK_END);
                long size = std::ftell(file);
                rewind(file);

                if (size < 0) {
                    fclose(file);
                    throw std::runtime_error("Nie udalo sie uzyskac rozmiaru pliku: " + filepath);
                }

                std::vector<char> buffer(size);
                size_t bytes = std::fread(buffer.data(), 1, size, file);
                std::fclose(file);
                
                frag_info.pCode = reinterpret_cast<const uint32_t*>(buffer.data());
                frag_info.codeSize = buffer.size();

                tecma_engine_status_messenger::vulkan_component_status(frag_shaders[i], vkCreateShaderModule(_device->get_device(), &frag_info, nullptr, &frag_shaders[i]), VK_OBJECT_TYPE_SHADER_MODULE, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

                    shader_stages.push_back(
                        VkPipelineShaderStageCreateInfo{
                            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                            .pNext = nullptr,
                            .flags = 0,
                            .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
                            .module = frag_shaders[i],
                            .pName = frag_shaders_names[i].c_str(),
                            .pSpecializationInfo = nullptr              
                        }
                    );

            }

        }
        
    }

};*/