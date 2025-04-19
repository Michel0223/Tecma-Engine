#include "tecma_engine.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA__::__TECMA__(__TECMA_ENGINE_WINDOW_FLAGS__ _window_flags, 
                         __TECMA_ENGINE_WINDOW_SETTINGS_FLAGS__ _window_settings_flags,
                         __TECMA_ENGINE_GPU_USAGE_FLAGS__ _gpu_usage_flags,
                         __TECMA_ENGINE_PRESENT_MODE_FLAGS__ _present_mode_flags
    )  {


    }

    __TECMA__::~__TECMA__() {


    }

    void __TECMA__::__init_engine__(const int _width, const int _height, const char* _window_title) {
        _tecma_core.__init_core__();

    }

};