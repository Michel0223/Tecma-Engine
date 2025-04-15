#include "tecma_engine_object.hpp"

namespace tecma_engine   {
    tecma_engine_object::tecma_engine_object(std::unique_ptr<tecma_engine_device> &_device)    {
        hello_triangle(_device);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_OBJECT);

    }

    const std::vector<vertex> &tecma_engine_object::get_vertices() const { return _vertices; }
    const std::vector<std::vector<int>> &tecma_engine_object::get_indices() const { return _indices; }

    void tecma_engine_object::bind_vertex_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer) {
        VkDeviceSize offsets[] = {0};
        
        vkCmdBindVertexBuffers(_commandbuffer, 0, 1, &_vertex_buffer.get_buffer(), offsets);
    }

    void tecma_engine_object::draw_vertices(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer)  {
        vkCmdDraw(_commandbuffer, static_cast<uint32_t>(_vertices.size()), 1, 0, 0);

    }

    void tecma_engine_object::hello_triangle(std::unique_ptr<tecma_engine_device> &_device)   {
        _vertices.push_back({{0.0f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}});
        _vertices.push_back({{0.5f, 0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}});
        _vertices.push_back({{-0.5f, 0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}});

        VkDeviceSize _vertex_size = sizeof(_vertices[0]) * static_cast<uint32_t>(_vertices.size());
        _vertex_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, _vertex_size, _vertices.data(), _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());
        
    }

    void tecma_engine_object::clear_object_class(std::unique_ptr<tecma_engine_device> &_device)  {
        _vertex_buffer.clean_buffer_class(_device->get_device());

        _vertices.clear();
        _indices.clear();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_OBJECT);

    }

};