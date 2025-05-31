#ifndef TECMA_ENGINE_WINDOW_HPP
#define TECMA_ENGINE_WINDOW_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaWindow   {
        public:
            TecmaWindow(
                const char* WindowTitle
            );

            GLFWwindow* &GetWindow();
            const int &GetWidth() const;
            const int &GetHeight() const;

            void CleanWindowClass();
            bool WasWindowResized();

        private:
            GLFWwindow* Window;
            int CurrentWindowWidth;
            int CurrentWindowHeight;

            void CreateWindow(
                const char* WindowTitle
            );

    };

};

#endif