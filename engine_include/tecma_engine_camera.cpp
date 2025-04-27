#include "tecma_engine_camera.hpp"
/*
namespace __TECMA_ENGINE__  {
    tecma_engine_camera::tecma_engine_camera(std::unique_ptr<tecma_engine_pipeline> &_pipeline, std::unique_ptr<tecma_engine_device> &_device, glm::vec3 camera_position, glm::vec3 camera_rotation, float camera_fov_radians, float camera_near, float camera_far, float aspect_ratio) : device(_device->get_device()), _camera_position(camera_position), _camera_rotation(camera_rotation), _camera_fov_radians(camera_fov_radians), _camera_far(camera_far), _camera_near(camera_near), _camera_aspect_ratio(aspect_ratio)   {
        if(_camera_fov_radians < 0 || _camera_aspect_ratio < 0 || _camera_far <= _camera_near)
            throw std::runtime_error("Nie udalo sie utworzyc kamery, FOV musi byc wiekszy od zera i mniejszy od jednego radiana (180 stopni)!\nAspect ratio musi byc wiekszy od zera!\n wartosc far musi byc wieksza od near!\n");

        init_projection();
        update_view_matrix();
        init_model_matrix();

        VkDeviceSize _camera_ubo_size = sizeof(uniform_buffer);
        _camera_buffer.create_buffer(_device->get_device(), _device->get_physical_device(), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, _camera_ubo_size, &_camera_uniform_buffer, _device->get_present_index(), _device->get_graphics_index(), _device->get_queue_family_indices());
        
        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CAMERA);

    }

    const uniform_buffer &tecma_engine_camera::get_camera_uniform_buffer() const { return _camera_uniform_buffer; }
    const tecma_engine_buffer &tecma_engine_camera::get_camera_buffer() const { return _camera_buffer; }
    const float &tecma_engine_camera::get_camera_step_size() const { return _camera_step_size; }
    const float &tecma_engine_camera::get_camera_turn_size() const { return _camera_turn_size; }
    const glm::vec3 &tecma_engine_camera::get_position() const { return _camera_position; }
    const glm::vec3 &tecma_engine_camera::get_rotation() const { return _camera_rotation; }

    void tecma_engine_camera::clean_camera_class() {
        _camera_buffer.clean_buffer_class(device);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CAMERA);
    
    }

    void tecma_engine_camera::camera_moved_around(glm::vec3 movement) {


        update_view_matrix();
        _camera_buffer.update_buffer(device, &_camera_uniform_buffer, sizeof(_camera_uniform_buffer));

    }

    void tecma_engine_camera::update_view_matrix() {
        glm::vec3 forward = {
            glm::cos(glm::radians(_camera_rotation.x)) * glm::sin(glm::radians(_camera_rotation.y)),
            glm::sin(glm::radians(_camera_rotation.x)),
            glm::cos(glm::radians(_camera_rotation.x)) * glm::cos(glm::radians(_camera_rotation.y))
        };
    
        glm::vec3 camera_target = _camera_position + forward;
        glm::vec3 world_up = {0.0f, 1.0f, 0.0f};
    
        _camera_uniform_buffer.view = glm::lookAt(_camera_position, camera_target, world_up);
    }
    

    void tecma_engine_camera::init_projection() {
        _camera_uniform_buffer.projection = glm::perspective(
            _camera_fov_radians,
            _camera_aspect_ratio,
            _camera_near,
            _camera_far
        );

        _camera_uniform_buffer.projection[1][1] *= -1.0f; 

    }

    void tecma_engine_camera::init_model_matrix() {
        glm::mat4 translation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f));
        glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        glm::mat4 scale = glm::scale(glm::mat4(1.0f), glm::vec3(10.0f));
    
        _camera_uniform_buffer.model = translation * rotation * scale;
    }

};*/