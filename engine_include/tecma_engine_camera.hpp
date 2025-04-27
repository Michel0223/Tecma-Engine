#ifndef TECMA_ENGINE_CAMERA_HPP
#define TECMA_ENGINE_CAMERA_HPP

/*

#include "tecma_engine_object.hpp"

namespace __TECMA_ENGINE__  {
    class tecma_engine_camera   {
        public:
            tecma_engine_camera(std::unique_ptr<tecma_engine_pipeline> &_pipeline, std::unique_ptr<tecma_engine_device> &_device, glm::vec3 camera_position, glm::vec3 camera_rotation, float camera_fov_radians, float camera_near, float camera_far, float aspect_ratio); 

            const uniform_buffer &get_camera_uniform_buffer() const;
            const tecma_engine_buffer &get_camera_buffer() const;
            const float &get_camera_step_size() const;
            const float &get_camera_turn_size() const;
            const glm::vec3 &get_position() const;
            const glm::vec3 &get_rotation() const;

            void clean_camera_class();
            void camera_moved_around(glm::vec3 movement);
            void camera_rotated_around();

        private:
            void update_view_matrix();

            uniform_buffer _camera_uniform_buffer;
            glm::vec3 _camera_position; 
            glm::vec3 _camera_rotation; 
            float _camera_fov_radians; 
            float _camera_near; 
            float _camera_far;
            float _camera_aspect_ratio;
            float _camera_step_size = 0.01f;
            float _camera_turn_size = glm::radians(0.05f);

            const VkDevice &device;

            tecma_engine_buffer _camera_buffer;

            void init_model_matrix();
            void init_projection();
    
    };

};*/

#endif