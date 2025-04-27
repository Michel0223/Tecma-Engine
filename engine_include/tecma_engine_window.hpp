#ifndef TECMA_ENGINE_WINDOW_HPP
#define TECMA_ENGINE_WINDOW_HPP

#include "tecma_engine_core.hpp"

namespace __TECMA_ENGINE__  {
    class __TECMA_ENGINE_WINDOW__ {
        public:
            __TECMA_ENGINE_WINDOW__(__TECMA_GLFW_WINDOW_PARAMETERS__ __window_components__);
            ~__TECMA_ENGINE_WINDOW__();

            __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ &__get_window_components__();

        private:
            __TECMA_GLFW_WINDOW_CREATION_COMPONENTS__ __dependencies__;

    };

};

/*

//////////////////////////////////////////////////////////////////
//                                                              //
// LINUX OS                                                     //
//                                                              //
// vertex shader                                                //
// glslangValidator -V shader.vert -o shader.vert.spv           //
//                                                              //
// fragment shader                                              //
// glslangValidator -V shader.frag -o shader.frag.spv           //
//                                                              //
// kompilacja                                                   //
// g++ -o app /home/michel0223/Pulpit/Tecma\ Engine/build       //
// /app.cpp /home/michel0223/Pulpit/Tecma\ Engine               //
// /engine_include/*.cpp -I/usr/include/glfw3 -I/usr/include    //
// /vulkan -I/home/michel0223/Pulpit/Tecma\ Engine              //
// /engine_include -L/usr/lib -L/usr/lib/x86_64-linux-gnu       //
//  -lglfw -lGL -lGLU -lvulkan -lX11 -lXrandr -lXi -lm          //
//                                                              //
//////////////////////////////////////////////////////////////////

#include "tecma_engine_buffer.hpp"

// g++ -o app  "/home/michel0223/Pulpit/Tecma Engine/build/app.cpp"  /home/michel0223/Pulpit/Tecma\ Engine/engine_include/*.cpp  -I"/usr/include/glfw3"  -I"/home/michel0223/Pulpit/vulkan/1.4.309.0/x86_64/include"  -I"/home/michel0223/Pulpit/Tecma Engine/engine_include"  -L"/home/michel0223/Pulpit/vulkan/1.4.309.0/x86_64/lib"  -L/usr/lib -L/usr/lib/x86_64-linux-gnu  -lglfw -lGL -lGLU -lvulkan -lX11 -lXrandr -lXi -lm

namespace __TECMA_ENGINE__  {
    class tecma_engine_window   {
        public:
            tecma_engine_window(const int &width, const int& height, const char* title);

            void clean_window_class();

            GLFWwindow *get_window();
            const int &get_width() const;
            const int &get_height() const;
            const char *get_title() const;

            bool was_resized(const int &w, const int &h);

        private:
            void create_window();
            void tecma_engine_window_success();

            GLFWwindow* _window;
            int _height;
            int _width;
            const char* _title;
            
    };

};*/

#endif