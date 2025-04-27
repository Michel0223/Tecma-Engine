#include "tecma_engine.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA__::__TECMA__(__TECMA_GLFW_WINDOW_PARAMETERS__ _window_parameters,
                         __TECMA_VK_DEVICE_PARAMETERS__ _device_parameters,
                         __TECMA_VK_SWAPCHAIN_PARAMETERS__ _swapchain_parameters
    ) {
        __window__ = std::make_unique<__TECMA_ENGINE_WINDOW__>(_window_parameters);
        __devices__.push_back(std::make_unique<__TECMA_ENGINE_DEVICE__>(_device_parameters));
        __device_count__++;
        __swapchain__ = std::make_unique<__TECMA_ENGINE_SWAPCHAIN__>(_swapchain_parameters);
        __renderer__ = std::make_unique<__TECMA_ENGINE_RENDERER__>();
        __tecma_core__.__init_core__(
            __window__->__get_window_components__(), 
            __devices__[__device_count__ - 1]->__get_device_components__(),
            __swapchain__->__get_swapchain_components__(),
            __renderer__->__get_renderer_components__()
        );

    }

    __TECMA__::~__TECMA__() {


    }

};