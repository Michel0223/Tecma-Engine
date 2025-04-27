#ifndef TECMA_ENGINE_HPP
#define TECMA_ENGINE_HPP

#include "tecma_engine_window.hpp"
#include "tecma_engine_device.hpp"
#include "tecma_engine_swapchain.hpp"
#include "tecma_engine_renderer.hpp"
#include "tecma_engine_pipeline.hpp"

namespace __TECMA_ENGINE__  {
    class __TECMA__ {
        public: 
            __TECMA__(
                __TECMA_GLFW_WINDOW_PARAMETERS__ _window_parameters,
                __TECMA_VK_DEVICE_PARAMETERS__ _device_parameters,
                __TECMA_VK_SWAPCHAIN_PARAMETERS__ _swapchain_parameters
            );

            ~__TECMA__();

            __TECMA__(const __TECMA__&) = delete;
            __TECMA__& operator=(const __TECMA__&) = delete;

        private:
            __TECMA_ENGINE_CORE__ __tecma_core__;

            std::vector<std::unique_ptr<__TECMA_ENGINE_DEVICE__>> __devices__;
            int __device_count__ = 0;
            std::unique_ptr<__TECMA_ENGINE_WINDOW__> __window__;
            std::unique_ptr<__TECMA_ENGINE_SWAPCHAIN__> __swapchain__;
            std::unique_ptr<__TECMA_ENGINE_RENDERER__> __renderer__;
        
    };

};

#endif