#include "tecma_engine_camera.hpp"

namespace tecma_engine  {
    tecma_engine_camera::tecma_engine_camera(std::unique_ptr<tecma_engine_pipeline> &_pipeline, std::unique_ptr<tecma_engine_device> &_device, glm::vec3 camera_position, glm::vec3 camera_rotation, float camera_fov_radians, float camera_near, float camera_far, float aspect_ratio) : _camera_position(camera_position), _camera_rotation(camera_rotation), _camera_fov_radians(camera_fov_radians), _camera_far(camera_far), _camera_near(camera_near), _camera_aspect_ratio(aspect_ratio)   {
        if(_camera_fov_radians < 0 || _camera_aspect_ratio < 0 || _camera_far <= _camera_near)
            throw std::runtime_error("Nie udalo sie utworzyc kamery, FOV musi byc wiekszy od zera i mniejszy od jednego radiana (180 stopni)!\nAspect ratio musi byc wiekszy od zera!\n wartosc far musi byc wieksza od near!\n");

        init_model_matrix();
        update_view_matrix();
        init_projection();

        VkDeviceSize _camera_ubo_size = sizeof(uniform_buffer);
        _camera_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, _camera_ubo_size, &_camera_uniform_buffer, _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());
        
        for(int i = 0; i < tecma_engine_swapchain::MAX_FRAME_IN_FLIGHT; i++)
            _pipeline->update_descriptor_set(_device, _camera_buffer.get_buffer(), i);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CAMERA);

    }

    const uniform_buffer &tecma_engine_camera::get_camera_uniform_buffer() const { return _camera_uniform_buffer; }
    const tecma_engine_buffer &tecma_engine_camera::get_camera_buffer() const { return _camera_buffer; }

    void tecma_engine_camera::clean_camera_class(std::unique_ptr<tecma_engine_device> &_device) {
        _camera_buffer.clean_buffer_class(_device->get_device());

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CAMERA);
    
    }

    void tecma_engine_camera::rotate_camera_left(std::unique_ptr<tecma_engine_device> &_device) {
        if(_camera_rotation.y + 0.1f < 360.0f)
            _camera_rotation.y += 0.1f;
        else
            _camera_rotation.y = 0.0f;

        update_view_matrix();
        _camera_buffer.update_buffer(_device->get_device(), &_camera_uniform_buffer, sizeof(_camera_uniform_buffer));

    }

    void tecma_engine_camera::update_view_matrix()  {
        glm::vec3 forward = {
            glm::cos(glm::radians(_camera_rotation.x)) * glm::sin(glm::radians(_camera_rotation.y)),
            glm::sin(glm::radians(_camera_rotation.x)),
            glm::cos(glm::radians(_camera_rotation.x)) * glm::cos(glm::radians(_camera_rotation.y))
        };  

        glm::vec3 world_up = {0.0f, 1.0f, 0.0f};

        glm::vec3 right = glm::normalize(glm::cross(world_up, forward));
        glm::vec3 up = glm::normalize(glm::cross(forward, right));

        _camera_uniform_buffer.view[0][0] = right.x;
        _camera_uniform_buffer.view[0][1] = right.y;
        _camera_uniform_buffer.view[0][2] = right.z;
        _camera_uniform_buffer.view[0][3] = 0;
        _camera_uniform_buffer.view[1][0] = up.x; 
        _camera_uniform_buffer.view[1][1] = up.y;
        _camera_uniform_buffer.view[1][2] = up.z;
        _camera_uniform_buffer.view[1][3] = 0;
        _camera_uniform_buffer.view[2][0] = forward.x;
        _camera_uniform_buffer.view[2][1] = forward.y;
        _camera_uniform_buffer.view[2][2] = forward.z;
        _camera_uniform_buffer.view[2][3] = 0;
        _camera_uniform_buffer.view[3][0] = -glm::dot(_camera_position, right);
        _camera_uniform_buffer.view[3][1] = -glm::dot(_camera_position, up);
        _camera_uniform_buffer.view[3][2] = -glm::dot(_camera_position, forward);
        _camera_uniform_buffer.view[3][3] = 1;

    }

    void tecma_engine_camera::init_projection() {
        float top = _camera_near * tan(_camera_fov_radians / 2);
        float bottom = -top;
        float right = top * _camera_aspect_ratio;
        float left = -right;

        _camera_uniform_buffer.projection[0][0] = 2 * _camera_near / (right - left);
        _camera_uniform_buffer.projection[0][1] = 0;
        _camera_uniform_buffer.projection[0][2] = (right + left) / (right - left);
        _camera_uniform_buffer.projection[0][3] = 0;
        _camera_uniform_buffer.projection[1][0] = 0;
        _camera_uniform_buffer.projection[1][1] = 2 * _camera_near / (top - bottom); // tutaj * (-1)
        _camera_uniform_buffer.projection[1][2] = (top + bottom) / (top - bottom);
        _camera_uniform_buffer.projection[1][3] = 0;
        _camera_uniform_buffer.projection[2][0] = 0;
        _camera_uniform_buffer.projection[2][1] = 0;
        _camera_uniform_buffer.projection[2][2] = -(_camera_far + _camera_near) / (_camera_far - _camera_near); 
        _camera_uniform_buffer.projection[2][3] = -2 * _camera_far * _camera_near / (_camera_far - _camera_near);
        _camera_uniform_buffer.projection[3][0] = 0;
        _camera_uniform_buffer.projection[3][1] = 0;
        _camera_uniform_buffer.projection[3][2] = -1;
        _camera_uniform_buffer.projection[3][3] = 0;

    }

    void tecma_engine_camera::init_model_matrix()   {
        glm::mat4 translation_mat = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 1.0f, 1.0f));
        glm::mat4 scale_mat = glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 2.0f, 2.0f));
        glm::mat4 rotation_mat = glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(1.0f, 1.0f, 1.0f));

        _camera_uniform_buffer.model = translation_mat * rotation_mat * scale_mat;

    }

};