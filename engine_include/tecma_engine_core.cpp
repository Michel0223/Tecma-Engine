#include "tecma_engine_core.hpp"

namespace tecma_engine  {
    tecma_engine_core::tecma_engine_core(const int &width, const int& height, const char* title, VkSurfaceFormatKHR requested_format, VkPresentModeKHR requested_present_mode, const std::string &vert_path, const std::string &frag_path)  {
        _window = std::make_unique<tecma_engine_window>(width, height, title);
        _device = std::make_unique<tecma_engine_device>(_window->get_window(), requested_format, requested_present_mode);
        _swapchain = std::make_unique<tecma_engine_swapchain>(_device);
        _renderer = std::make_unique<tecma_engine_renderer>(_window, _device, _swapchain, vert_path, frag_path);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CORE);

        _renderer->main_loop(_device, _swapchain, _window);

    }

    tecma_engine_core::~tecma_engine_core() {                
        vkDeviceWaitIdle(_device->get_device());
        
        _renderer->clean_renderer_class(_device);
        _renderer.reset();
        _swapchain->clean_swapchain_class(_device);
        _swapchain.reset();
        _device->clean_device_class();
        _device.reset();
        _window->clean_window_class();
        _window.reset();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_CORE);

    }

};