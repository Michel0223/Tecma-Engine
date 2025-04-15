#ifndef TECMA_ENGINE_OBJECT_HPP
#define TECMA_ENGINE_OBJECT_HPP

#include "tecma_engine_pipeline.hpp"

namespace tecma_engine   {
    class tecma_engine_object    {
        public:
            tecma_engine_object(std::unique_ptr<tecma_engine_device> &_device);

            const std::vector<vertex> &get_vertices() const;
            const std::vector<std::vector<int>> &get_indices() const;

            void hello_triangle(std::unique_ptr<tecma_engine_device> &_device);
            void clear_object_class(std::unique_ptr<tecma_engine_device> &_device);
            void bind_vertex_buffer(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer);
            void draw_vertices(std::unique_ptr<tecma_engine_device> &_device, VkCommandBuffer &_commandbuffer);

        private:

            std::vector<vertex> _vertices;
            std::vector<std::vector<int>> _indices;
            
            tecma_engine_buffer _vertex_buffer;

    };

};

#endif