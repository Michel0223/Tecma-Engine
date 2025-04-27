#ifndef TECMA_ENGINE_RENDERER_HPP
#define TECMA_ENGINE_RENDERER_HPP

#include "tecma_engine_core.hpp"

namespace __TECMA_ENGINE__  {
    class __TECMA_ENGINE_RENDERER__ {
        public:
            __TECMA_ENGINE_RENDERER__();
            
            __TECMA_VK_RENDERER_CREATION_COMPONENTS__ &__get_renderer_components__();

        private:

            __TECMA_VK_RENDERER_CREATION_COMPONENTS__ __renderer_components__;

    };

};

/*

#include "tecma_engine_program_controler.hpp"

namespace __TECMA_ENGINE__   {
    class tecma_engine_renderer  {
        public:
            tecma_engine_renderer(std::unique_ptr<tecma_engine_window> &_window, std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, const std::string &vert_path, const std::string &frag_path);

            void clean_renderer_class(std::unique_ptr<tecma_engine_device> &_device);
            void draw_frame(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, std::unique_ptr<tecma_engine_window> &_window);
            void main_loop(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, std::unique_ptr<tecma_engine_window> &_window);

        private:
            std::vector<VkCommandBuffer> _commandbuffers;
            
            uint32_t frame_index = 0;

            std::unique_ptr<tecma_engine_program_controler> controler = nullptr;
            std::unique_ptr<tecma_engine_pipeline> _pipeline = nullptr;
            std::unique_ptr<tecma_engine_object> _object = nullptr;
            std::unique_ptr<tecma_engine_camera> _camera = nullptr;

            std::atomic<bool> application_running = true;
            bool window_is_gone = false;

            void refresh_window(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain);
            void create_command_buffers(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain);
            void record_command_buffer(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, int image_index);

    };

};*/

#endif