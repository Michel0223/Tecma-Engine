#include "tecma_engine.hpp"

namespace __TECMA__ {
    __TECMA_ENGINE__::__TECMA_ENGINE__(
        int __Width__, 
        int __Height__, 
        const char* __Title__
    ) {
        __window__ = std::make_unique<__WINDOW__>(
            __Width__, 
            __Height__, 
            __Title__
        );
        __device__ = std::make_unique<__DEVICE__>(
            __window__->__get_window__()
        );
        __swapchain__ = std::make_unique<__SWAPCHAIN__>(
            __device__->__get_device__(),
            __device__->__get_swapchain_support__()
        );
        __graphics_pipeline__ = std::make_unique<__PIPELINE__>(
            __device__->__get_device__(),
            __GRAPHICS__,
            __device__->__get_swapchain_support__(),
            __swapchain__->__get_render_pass__()
        );

        std::cout << "fizz\n";

    }

    __TECMA_ENGINE__::~__TECMA_ENGINE__() {


    }

}