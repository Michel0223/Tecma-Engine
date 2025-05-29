#include "tecma_engine_buffer.hpp"

namespace TecmaEngine   {
    TecmaBuffer::TecmaBuffer()  {


    }

    const VkBuffer &TecmaBuffer::GetBuffer() const { return Buffer; }
    const VkBufferView &TecmaBuffer::GetBufferView() const { return BufferView; }
    const VkDeviceMemory &TecmaBuffer::GetMemory() const { return Memory; }
    const VkDeviceSize &TecmaBuffer::GetSize() const { return Size; }

    void TecmaBuffer::CleanBufferClass(
        const VkDevice& Device
    )   {
        vkDestroyBuffer(
            Device,
            Buffer,
            nullptr
        );

        vkFreeMemory(
            Device,
            Memory,
            nullptr
        );

    }

    void TecmaBuffer::CreateBuffer(
        const VkDevice &Device,
        const VkPhysicalDevice &PhysicalDevice,
        const VkPhysicalDeviceMemoryProperties &MemoryProperties,
        const VkBufferUsageFlags UsageFlags,
        const std::vector<uint32_t> &UsedFamilyIndices,
        const VkDeviceSize BufferSize,
        void* BufferData
    )   {
        VkBufferCreateInfo Info{};
        VkMemoryAllocateInfo AllocInfo{};

        Size = BufferSize;

        Info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        Info.pNext = nullptr;
        Info.flags = 0;
        Info.usage = UsageFlags;
        Info.size = Size;
        Info.queueFamilyIndexCount = static_cast<uint32_t>(UsedFamilyIndices.size());
        Info.pQueueFamilyIndices = UsedFamilyIndices.data();
        Info.sharingMode = VK_SHARING_MODE_CONCURRENT;

        if(
            vkCreateBuffer(
                Device,
                &Info,
                nullptr,
                &Buffer
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to create VkBuffer!");
        
        VkMemoryRequirements MemoryRequirements;
        vkGetBufferMemoryRequirements(Device, Buffer, &MemoryRequirements);

        AllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        AllocInfo.pNext = nullptr;
        AllocInfo.memoryTypeIndex = FindMemoryTypeIndex(
            PhysicalDevice,
            MemoryRequirements.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            MemoryProperties
        );
        AllocInfo.allocationSize = MemoryRequirements.size;

        if(
            vkAllocateMemory(
                Device,
                &AllocInfo,
                nullptr,
                &Memory
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to allocate VkDeviceMemory!");

        if(
            vkBindBufferMemory(
                Device,
                Buffer,
                Memory,
                0
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to bind VkDeviceMemory!");

        MapBuffer(
            Device,
            BufferData
        );

    }

    void TecmaBuffer::MapBuffer(
        const VkDevice& Device,
        void* BufferData
    )   {
        void* Data;

        if(
            vkMapMemory(
                Device,
                Memory,
                0,
                Size,
                0,
                &Data
            )
            !=
            VK_SUCCESS
        ) throw std::runtime_error("Failed to map VkDeviceMemory!");

        memcpy(
            Data,
            BufferData,
            static_cast<size_t>(Size)
        );

        vkUnmapMemory(
            Device,
            Memory
        );

    }

};