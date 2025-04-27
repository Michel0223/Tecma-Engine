#include "tecma_engine_window.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA_ENGINE_WINDOW__::__TECMA_ENGINE_WINDOW__(__TECMA_GLFW_WINDOW_PARAMETERS__ __window_components__)   {
        __dependencies__.__parameters__ = __window_components__;

    }

    __TECMA_ENGINE_WINDOW__::~__TECMA_ENGINE_WINDOW__()   {

    }

    __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &__TECMA_ENGINE_WINDOW__::__get_window_components__() { return __dependencies__; }

}

/*

namespace __TECMA_ENGINE__  {
    tecma_engine_window::tecma_engine_window(const int &width, const int& height, const char* title) : _width(width), _height(height), _title(title)  {
        create_window();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_WINDOW);

    }

    void tecma_engine_window::clean_window_class()   {
        glfwDestroyWindow(_window);        
        glfwTerminate();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_WINDOW);

    }

    bool tecma_engine_window::was_resized(const int &w, const int &h) {
        if(w == _width && h == _height)
            return false;

        _width = w;
        _height = h;

        return true;

    }

    GLFWwindow *tecma_engine_window::get_window() { return _window; }
    const int &tecma_engine_window::get_width() const { return _width; }
    const int &tecma_engine_window::get_height() const { return _height; }
    const char *tecma_engine_window::get_title() const { return _title; }

    void tecma_engine_window::create_window()    {
        if(!glfwInit()) 
            throw std::runtime_error("Nie udalo sie przeprowadzic glfwInit() z powodzeniem!");

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        _window = glfwCreateWindow(_width, _height, _title, nullptr, nullptr);

        if(!_window)
            throw std::runtime_error("Nie udalo sie utworzyc okna dla tecma engine!\n");

    }

};*/