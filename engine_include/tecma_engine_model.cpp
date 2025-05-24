#include "tecma_engine_model.hpp"

namespace TecmaEngine   {
    TecmaModel::TecmaModel(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices        
    )    {
        HelloTriangle(
            Device,
            PhysicalDevice,
            MemoryProperties,
            UsedFamilyIndices
        );

    }

    const std::vector<TecmaVertex> &TecmaModel::GetVertices() const { return Vertices; }
    const std::vector<std::vector<int>> &TecmaModel::GetIndices() const { return Indices; }

    void TecmaModel::CleanModelClass(
        const VkDevice &Device
    )   {
        VertexBuffer.CleanBufferClass(
            Device
        );

        IndexBuffer.CleanBufferClass(
            Device
        );

    }

    void TecmaModel::BindModelVertices(
        const VkCommandBuffer &Commandbuffer
    )    {
        VkDeviceSize offsets[] = {0};

        vkCmdBindVertexBuffers(
            Commandbuffer,
            0,
            1,
            &VertexBuffer.GetBuffer(),
            offsets
        );

    }

    void TecmaModel::BindModelIndices(
        const VkCommandBuffer &Commandbuffer
    ) {
        VkDeviceSize offsets[] = {0};

        vkCmdBindIndexBuffer(
            Commandbuffer,
            IndexBuffer.GetBuffer(),
            0,
            VK_INDEX_TYPE_UINT16
        );

    }

    void TecmaModel::HelloTriangle(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices    
    )    {
        Vertices = {
            TecmaVertex{
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{
                {1.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{
                {0.0f, 1.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            }
        };

        Indices = {
            {
                0, 1, 2
            }
        };

        VertexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Vertices[0]) * Vertices.size(),
            Vertices.data()
        );

        IndexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Indices[0]) * Indices.size(),
            Indices.data()
        );

    }

};