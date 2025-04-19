#include "tecma_engine.hpp"

using namespace __TECMA_ENGINE__;

int main(int argc, char** argv)  {
    const int width = 800;
    const int height = 800;
    const char* title = "window";
    const std::string vert_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/vertex";
    const std::string frag_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/fragment";

    __TECMA__ app(
        __TECMA_ENGINE_SINGLE_WINDOW__,
        __TECMA_ENGINE_WINDOW_RESIZABLE__,
        __TECMA_ENGINE_USING_SINGLE_GPU__,
        __TECMA_ENGINE_PRESENT_MODE_DONT_CARE__
    ); 
    app.__init_engine__(500, 500, "asdasfwrsr");

    return 0;

}