#ifndef TECMA_ENGINE_HPP
#define TECMA_ENGINE_HPP

#include "tecma_engine_window.hpp"
#include "tecma_engine_device.hpp"
#include "tecma_engine_render_system.hpp"

namespace TecmaEngine   {
    class Tecma {
        public:
            Tecma(
                uint32_t AppMajorVersion,
                uint32_t AppMinorVersion,
                uint32_t AppPatchVersion,
                const std::string &AppName
            );

            ~Tecma();

            void RunApplication();

        private:

            std::unique_ptr<TecmaCore> Core = nullptr;
            std::unique_ptr<TecmaWindow> Window = nullptr;
            std::unique_ptr<TecmaDevice> Device = nullptr;
            std::unique_ptr<TecmaRenderSystem> RenderSystem = nullptr;

            bool TecmaEngineRunning = true;

    };

}

#endif