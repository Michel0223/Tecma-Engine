#include "tecma_engine_buffer.hpp"

namespace tecma_engine  {
    tecma_engine_buffer::tecma_engine_buffer()  {
        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_BUFFER);

    }

    const VkBuffer &tecma_engine_buffer::get_buffer() const { return _buffer; }
    const VkDeviceMemory &tecma_engine_buffer::get_memory() const { return _memory; }
    const VkDeviceSize &tecma_engine_buffer::get_size() const { return _size; }

    uint32_t tecma_engine_buffer::find_memory_type(const VkPhysicalDevice &_device, uint32_t type_filter, VkMemoryPropertyFlags properties) {
        VkPhysicalDeviceMemoryProperties memory_properties;
        vkGetPhysicalDeviceMemoryProperties(_device, &memory_properties);

        for (uint32_t i = 0; i < memory_properties.memoryTypeCount; i++) {
            if((type_filter & (1 << i)) && (memory_properties.memoryTypes[i].propertyFlags & properties) == properties) 
                return i;
        }

        throw std::runtime_error("Nie udalo sie znalezc odpowiedniego memory type!");

    }
    
    void tecma_engine_buffer::create_buffer(const VkDevice &_device, const VkPhysicalDevice _physical_device, VkBufferUsageFlags usage, VkDeviceSize init_size, const void* buffer_data, uint32_t present_index, uint32_t graphics_index, std::vector<uint32_t> queue_family_indices)   {
        VkBufferCreateInfo buffer_info{};
        _size = init_size;

        buffer_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        buffer_info.pNext = nullptr;
        buffer_info.flags = 0;
        buffer_info.size = _size;
        
        if(present_index != graphics_index)   { 
            buffer_info.pQueueFamilyIndices = queue_family_indices.data();
            buffer_info.queueFamilyIndexCount = static_cast<uint32_t>(queue_family_indices.size());
            buffer_info.sharingMode = VK_SHARING_MODE_CONCURRENT;
        }
        else    {
            buffer_info.pQueueFamilyIndices = nullptr;
            buffer_info.queueFamilyIndexCount = 0;
            buffer_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;    
        }
        buffer_info.usage = usage; 

        tecma_engine_status_messenger::vulkan_component_status(_buffer, vkCreateBuffer(_device, &buffer_info, nullptr, &_buffer), VK_OBJECT_TYPE_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_CREATE);

        VkMemoryRequirements memory_requirements;

        vkGetBufferMemoryRequirements(_device, _buffer, &memory_requirements);

        VkPhysicalDeviceMemoryProperties memory_properties;

        vkGetPhysicalDeviceMemoryProperties(_physical_device, &memory_properties);

        uint32_t index = find_memory_type(_physical_device, memory_requirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        VkMemoryAllocateInfo alloc_info{};

        alloc_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        alloc_info.pNext = nullptr;
        alloc_info.allocationSize = memory_requirements.size;
        alloc_info.memoryTypeIndex = index;

        tecma_engine_status_messenger::vulkan_component_status(_memory, vkAllocateMemory(_device, &alloc_info, nullptr, &_memory), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_ALLOCATE);
        tecma_engine_status_messenger::vulkan_component_status(_memory, vkBindBufferMemory(_device, _buffer, _memory, 0), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_BIND);

        void* data;
        tecma_engine_status_messenger::vulkan_component_status(_memory, vkMapMemory(_device, _memory, 0, _size, 0, &data), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_MAP);
        memcpy(data, buffer_data, static_cast<size_t>(_size));
        vkUnmapMemory(_device, _memory);

    }

    void tecma_engine_buffer::clean_buffer_class(const VkDevice &_device)  {
        tecma_engine_status_messenger::vulkan_component_status(_device, vkDeviceWaitIdle(_device), VK_OBJECT_TYPE_DEVICE, tecma_engine_status_messenger::VK_FUNCTION_MODE_WAIT);      
        
        vkDestroyBuffer(_device, _buffer, nullptr);
        vkFreeMemory(_device, _memory, nullptr);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_BUFFER);

    }

    void tecma_engine_buffer::update_buffer(const VkDevice &_device, void* data, VkDeviceSize new_size)  {
        void* mapped_memory;

        VkMappedMemoryRange memory_range{};
        memory_range.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
        memory_range.pNext = nullptr;
        memory_range.memory = _memory;
        memory_range.size = _size;

        _size = new_size;

        tecma_engine_status_messenger::vulkan_component_status(_memory, vkMapMemory(_device, _memory, 0, _size, 0, &mapped_memory), VK_OBJECT_TYPE_DEVICE_MEMORY, tecma_engine_status_messenger::VK_FUNCTION_MODE_MAP);
        memcpy(mapped_memory, data, _size);
        vkUnmapMemory(_device, _memory);

    }

    void tecma_engine_buffer::unmap_buffer()    {


    }

};