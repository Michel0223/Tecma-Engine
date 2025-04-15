#ifndef TECMA_ENGINE_CORE_HPP
#define TECMA_ENGINE_CORE_HPP

#include "tecma_engine_renderer.hpp"

namespace tecma_engine  {
    class tecma_engine_core {
        public:
            tecma_engine_core(const int &width, const int& height, const char* title, VkSurfaceFormatKHR requested_format, VkPresentModeKHR requested_present_mode, const std::string &vert_path, const std::string &frag_path);
            ~tecma_engine_core();

        private:

            std::unique_ptr<tecma_engine_window> _window = nullptr;
            std::unique_ptr<tecma_engine_device> _device = nullptr;
            std::unique_ptr<tecma_engine_swapchain> _swapchain = nullptr;
            std::unique_ptr<tecma_engine_renderer> _renderer = nullptr;

    };

};

#endif
