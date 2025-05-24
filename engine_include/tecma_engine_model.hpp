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
                const std::vector<uint32_t> &UsedFamilyIndices
            );

            const std::vector<TecmaVertex> &GetVertices() const;
            const std::vector<std::vector<int>> &GetIndices() const;

            void CleanModelClass(
                const VkDevice &Device
            );

            void BindModelVertices(
                const VkCommandBuffer &Commandbuffer
            );
            void BindModelIndices(
                const VkCommandBuffer &Commandbuffer
            );

        private:
            TecmaBuffer VertexBuffer;
            TecmaBuffer IndexBuffer;

            std::vector<TecmaVertex> Vertices;
            std::vector<std::vector<int>> Indices;

            void HelloTriangle(
                const VkDevice &Device, 
                const VkPhysicalDevice &PhysicalDevce, 
                const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
                const std::vector<uint32_t> &UsedFamilyIndices
            );

    };

};

#endif