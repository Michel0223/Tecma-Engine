#ifndef TECMA_ENGINE_HPP
#define TECMA_ENGINE_HPP

#include "tecma_window.hpp"
#include "tecma_device.hpp"
#include "tecma_swapchain.hpp"
#include "tecma_pipeline.hpp"

namespace __TECMA__ {
    class __TECMA_ENGINE__  {
        public:
            __TECMA_ENGINE__(
                int __Width__, 
                int __Height__, 
                const char* __Title__
            );
            ~__TECMA_ENGINE__();

        private:

            std::unique_ptr<__WINDOW__> __window__ = nullptr;
            std::unique_ptr<__DEVICE__> __device__ = nullptr;
            std::unique_ptr<__SWAPCHAIN__> __swapchain__ = nullptr;
            std::unique_ptr<__PIPELINE__> __graphics_pipeline__ = nullptr;

    };

};

#endif
