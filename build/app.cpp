#include "tecma_engine_core.hpp"

int main(int argc, char** argv)  {
    const int width = 800;
    const int height = 800;
    const char* title = "window";
    const std::string vert_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/vertex";
    const std::string frag_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/fragment";
        
    tecma_engine::tecma_engine_core app(width, height, title, VkSurfaceFormatKHR{VK_FORMAT_B8G8R8A8_SRGB, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR}, VK_PRESENT_MODE_MAILBOX_KHR, vert_path, frag_path);

    return 0;

}