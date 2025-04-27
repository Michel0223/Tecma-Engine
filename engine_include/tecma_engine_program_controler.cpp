#include "tecma_engine_program_controler.hpp"

/*

namespace __TECMA_ENGINE__  {
  
    tecma_engine_program_controler::tecma_engine_program_controler(std::unique_ptr<tecma_engine_window> &_window)   {
        glfwSetKeyCallback(_window->get_window(), keyboard_callback);            

    }
       
    void tecma_engine_program_controler::keyboard_callback(GLFWwindow *window, int key, int scancode, int action, int mods)  {
        tecma_engine_camera* camera = static_cast<tecma_engine_camera*>(glfwGetWindowUserPointer(window));
        
        std::cout << "lol" << std::endl;

        if(key == GLFW_KEY_W && action == GLFW_PRESS)   {
            camera->camera_moved_around(
                {   
                    cos(camera->get_position().x) * sin(camera->get_position().y),
                    sin(camera->get_position().x),
                    cos(camera->get_position().x) * cos(camera->get_position().y)
                }
            );

        }
        else if(key == GLFW_KEY_W && action == GLFW_PRESS)  {
            camera->camera_moved_around(
                {   
                        cos(camera->get_position().x) * sin(camera->get_position().y),
                        sin(camera->get_position().x),
                        cos(camera->get_position().x) * cos(camera->get_position().y)
                }
            );

        }

    }

};*/
