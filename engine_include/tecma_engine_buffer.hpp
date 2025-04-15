#ifndef TECMA_ENGINE_BUFFER_HPP
#define TECMA_ENGINE_BUFFER_HPP

#include "tecma_engine_status_messenger.hpp"

namespace tecma_engine  {
    class tecma_engine_buffer    {
        public:
            tecma_engine_buffer();

            void create_buffer(const VkDevice &_device, const VkPhysicalDevice _physical_device, VkBufferUsageFlags usage, VkDeviceSize init_size, const void* buffer_data, uint32_t present_index, uint32_t graphics_index, std::vector<uint32_t> queue_family_indices);
            void clean_buffer_class(const VkDevice &_device);
            void map_buffer();
            void unmap_buffer();
            void bind_buffer();
            void update_buffer(const VkDevice &_device, void* data, VkDeviceSize new_size);
            static uint32_t find_memory_type(const VkPhysicalDevice &_device, uint32_t type_filter, VkMemoryPropertyFlags properties);

            const VkBuffer &get_buffer() const;
            const VkDeviceMemory &get_memory() const;
            const VkDeviceSize &get_size() const;

        private:
            VkBuffer _buffer;
            VkDeviceMemory _memory;
            VkDeviceSize _size;

    };

};

#endif