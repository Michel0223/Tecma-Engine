#ifndef TECMA_ENGINE_HPP
#define TECMA_ENGINE_HPP

#include "tecma_engine_device.hpp"

namespace __TECMA_ENGINE__  {
    typedef enum __TECMA_ENGINE_SHADERS_FLAGS__ {
        

    };

    class __TECMA__ {
        public: 
            __TECMA__(__TECMA_ENGINE_WINDOW_FLAGS__ _window_flags, 
                      __TECMA_ENGINE_WINDOW_SETTINGS_FLAGS__ _window_settings_flags,
                      __TECMA_ENGINE_GPU_USAGE_FLAGS__ _gpu_usage_flags,
                      __TECMA_ENGINE_PRESENT_MODE_FLAGS__ _present_mode_flags);

            ~__TECMA__();

            void __init_engine__(const int _width, const int _height, const char* _window_title);

        private:
            __TECMA_ENGINE_CORE__ _tecma_core;

            std::vector<__TECMA_ENGINE_DEVICE__> _devices;

    };

};

#endif