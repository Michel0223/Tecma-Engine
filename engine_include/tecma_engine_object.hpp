#ifndef TECMA_ENGINE_OBJECT_HPP
#define TECMA_ENGINE_OBJECT_HPP

/*

#include "tecma_engine_pipeline.hpp"

namespace __TECMA_ENGINE__   {
    struct polygon_indices  {
        uint16_t a;
        uint16_t b;
        uint16_t c;

    };

    class tecma_engine_object    {
        public:
            tecma_engine_object(std::unique_ptr<tecma_engine_device> &_device);

            const std::vector<vertex> &get_vertices() const;
            const std::vector<polygon_indices> &get_indices() const;
            const glm::vec3 get_object_world_position();

            void hello_triangle(std::unique_ptr<tecma_engine_device> &_device);
            void hello_cube(std::unique_ptr<tecma_engine_device> &_device);
            void clear_object_class(std::unique_ptr<tecma_engine_device> &_device);
            void bind_index_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer);
            void bind_vertex_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer);
            void draw_vertices(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer);

        private:

            std::vector<vertex> _vertices;
            std::vector<polygon_indices> _indices;
            glm::vec3 _world_position;

            tecma_engine_buffer _vertex_buffer;
            tecma_engine_buffer _index_buffer;

    };

};

*/

#endif