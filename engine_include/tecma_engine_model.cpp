#include "tecma_engine_model.hpp"

namespace TecmaEngine   {
    TecmaModel::TecmaModel(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices        
    )    {
        HelloCube(
            Device,
            PhysicalDevice,
            MemoryProperties,
            UsedFamilyIndices
        );

    }

    const std::vector<TecmaVertex> &TecmaModel::GetVertices() const { return Vertices; }
    const std::vector<uint16_t> &TecmaModel::GetIndices() const { return Indices; }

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
                {0.5f, 0.5f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{ 
                {0.5f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{
                {0.0f, 0.5f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            }
        };

        Indices = {
            0, 1, 2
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

    void TecmaModel::HelloCube(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices    
    )   {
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
                {0.0f, 0.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 0.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {0.0f, 1.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 1.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {0.0f, 1.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 1.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            }
            
        };            
            
        // 000 100 110 0, 1, 5,
        // 110 010 000 5, 4, 0,
        // 001 101 111 2, 3, 7,
        // 111 011 001 7, 6, 2,
        // 000 001 011 0, 2, 6,
        // 011 010 000 6, 4, 0,
        // 100 101 111 1, 3, 7,
        // 111 110 100 7, 5, 1,
        // 000 100 101 0, 1, 3,
        // 101 001 000 3, 2, 9,
        // 010 110 111 4, 5, 7,
        // 111 011 010 7. 6, 4
        
        Indices = {
            0, 1, 5,
            5, 4, 0,
            2, 3, 7,
            7, 6, 2,
            0, 2, 6,
            6, 4, 0,
            1, 3, 7,
            7, 5, 1,
            0, 1, 3,
            3, 2, 9,
            4, 5, 7,
            7, 6, 4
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