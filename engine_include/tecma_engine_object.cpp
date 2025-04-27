#include "tecma_engine_object.hpp"
/*
namespace __TECMA_ENGINE__   {
    tecma_engine_object::tecma_engine_object(std::unique_ptr<tecma_engine_device> &_device)    {
        hello_cube(_device);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_OBJECT);

    }

    const std::vector<vertex> &tecma_engine_object::get_vertices() const { return _vertices; }
    const std::vector<polygon_indices> &tecma_engine_object::get_indices() const { return _indices; }
    const glm::vec3 tecma_engine_object::get_object_world_position() { return _world_position; }

    void tecma_engine_object::bind_vertex_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer) {
        VkDeviceSize offsets[] = {0};
    
        vkCmdBindVertexBuffers(_commandbuffer, 0, 1, &_vertex_buffer.get_buffer(), offsets);
    }

    void tecma_engine_object::bind_index_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer)  {
        vkCmdBindIndexBuffer(_commandbuffer, _index_buffer.get_buffer(), 0, VK_INDEX_TYPE_UINT16);

    }

    void tecma_engine_object::draw_vertices(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer)  {
        vkCmdDrawIndexed(_commandbuffer, static_cast<uint32_t>(_indices.size()), 1, 0, 0, 0);

    }

    void tecma_engine_object::hello_triangle(std::unique_ptr<tecma_engine_device> &_device)   {
        _vertices.push_back({{0.0f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}});
        _vertices.push_back({{0.5f, 0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}});
        _vertices.push_back({{-0.5f, 0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}});

        _indices.push_back({0, 1, 2});

        VkDeviceSize _vertex_size = sizeof(_vertices[0]) * static_cast<uint32_t>(_vertices.size());
        _vertex_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, _vertex_size, _vertices.data(), _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());
        
        VkDeviceSize _index_size = sizeof(polygon_indices) * static_cast<uint32_t>(_indices.size());
        _index_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_INDEX_BUFFER_BIT, _index_size, _indices.data(), _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());

    }

    void tecma_engine_object::hello_cube(std::unique_ptr<tecma_engine_device> &_device)  {
        _vertices.push_back({{-1.0f, -1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}}); // 0
        _vertices.push_back({{-1.0f, -1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}}); // 1
        _vertices.push_back({{-1.0f,  1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}}); // 2
        _vertices.push_back({{-1.0f,  1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}}); // 3
        _vertices.push_back({{ 1.0f, -1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}}); // 4
        _vertices.push_back({{ 1.0f, -1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}}); // 5
        _vertices.push_back({{ 1.0f,  1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}}); // 6
        _vertices.push_back({{ 1.0f,  1.0f,  1.0f}, {1.0f, 0.0f, 0.0f}}); // 7

        _world_position = {0.0f, 0.0f, 0.0f};

        _indices = {
            {0, 1, 2}, 
            {2, 1, 3}, 
            {4, 6, 5}, 
            {5, 6, 7}, 
            {0, 4, 1}, 
            {1, 4, 5}, 
            {2, 3, 6}, 
            {6, 3, 7}, 
            {0, 2, 4}, 
            {4, 2, 6}, 
            {1, 5, 3}, 
            {3, 5, 7}  
        };

        VkDeviceSize _vertex_size = sizeof(vertex) * static_cast<uint32_t>(_vertices.size());
        _vertex_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, _vertex_size, _vertices.data(), _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());

        VkDeviceSize _index_size = sizeof(polygon_indices) * static_cast<uint32_t>(_indices.size());
        _index_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_INDEX_BUFFER_BIT, _index_size, _indices.data(), _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());

    }

    void tecma_engine_object::clear_object_class(std::unique_ptr<tecma_engine_device> &_device)  {
        _vertex_buffer.clean_buffer_class(_device->get_device());
        _index_buffer.clean_buffer_class(_device->get_device());

        _vertices.clear();
        _indices.clear();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_OBJECT);

    }

};

*/