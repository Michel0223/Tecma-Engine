#ifndef TECMA_ENGINE_MODEL_HPP
#define TECMA_ENGINE_MODEL_HPP

#include "tecma_engine_buffer.hpp"

namespace TecmaEngine   {
    class TecmaModel    {
        public:
            TecmaModel(
                const VkDevice &Device, 
                const VkPhysicalDevice &PhysicalDevce, 
                const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
                const std::vector<uint32_t> &UsedFamilyIndices,
                const std::string &ModelPath
            );

            const std::vector<TecmaVertex> &GetVertices() const;
            const std::vector<uint16_t> &GetIndices() const;

            void CleanModelClass(
                const VkDevice &Device
            );

            void BindModelVertices(
                const VkCommandBuffer &Commandbuffer
            );
            void BindModelIndices(
                const VkCommandBuffer &Commandbuffer
            );

            void LoadModel(
                const VkDevice &Device, 
                const VkPhysicalDevice &PhysicalDevce, 
                const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
                const std::vector<uint32_t> &UsedFamilyIndices,
                const std::string &ModelFilePath
            );

        private:
            TecmaBuffer VertexBuffer;
            TecmaBuffer IndexBuffer;

            std::vector<TecmaVertex> Vertices;
            std::vector<uint16_t> Indices;

            void HelloTriangle(
                const VkDevice &Device, 
                const VkPhysicalDevice &PhysicalDevce, 
                const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
                const std::vector<uint32_t> &UsedFamilyIndices
            );

            void HelloCube(
                const VkDevice &Device, 
                const VkPhysicalDevice &PhysicalDevce, 
                const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
                const std::vector<uint32_t> &UsedFamilyIndices    
            );

            void TriangulateShape(
                std::vector<int> &Face,
                std::vector<glm::vec3> &Verts,
                const int &Count
            ); 

    };

};

#endif