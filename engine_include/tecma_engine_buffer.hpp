#ifndef TECMA_ENGINE_BUFFER_HPP
#define TECMA_ENGINE_BUFFER_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine {
    class TecmaBuffer   {
        public:
            TecmaBuffer();

            const VkBuffer &GetBuffer() const;
            const VkBufferView &GetBufferView() const;
            const VkDeviceMemory &GetMemory() const;
            const VkDeviceSize &GetSize() const;

            void CleanBufferClass(
                const VkDevice& Device
            );

            void CreateBuffer(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevce,
                const VkPhysicalDeviceMemoryProperties &MemoryProperties,
                const VkBufferUsageFlags UsageFlags,
                const std::vector<uint32_t> &UsedFamilyIndices,
                const VkDeviceSize BufferSize,
                void* BufferData
            );

        private:
            VkBuffer Buffer;
            VkBufferView BufferView;
            VkDeviceMemory Memory;
            VkDeviceSize Size;

            void MapBuffer(
                const VkDevice& Device,
                void* BufferData
            );
            void UpdateBuffer(
                const VkDevice& Device
            );

    };

};

#endif