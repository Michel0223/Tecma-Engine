#include "tecma_engine.hpp"

using namespace __TECMA_ENGINE__;

int main(int argc, char** argv)  {
    const std::string vert_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/vertex";
    const std::string frag_path = "/home/michel0223/Pulpit/Tecma Engine/shaders/fragment";

    __TECMA_GLFW_WINDOW_PARAMETERS__ window_par;
    window_par.__width__ = 800;
    window_par.__height__ = 800;
    window_par.__title__ = "lmao";
    window_par.__flags__ = __TECMA_ENGINE_SINGLE_WINDOW__;
    window_par.__window_settings_flags__ = __TECMA_ENGINE_WINDOW_RESIZABLE__;

    __TECMA_VK_DEVICE_PARAMETERS__ device_par;
    device_par.__device_flags__ = __TECMA_ENGINE_USING_SINGLE_GPU__;
    device_par.__purpose__ = __TECMA_ENGINE_DEVICE_PURPOSE_ALL_COMPATIBLE__;
    device_par.__p_next__ = nullptr;
    device_par.__create_flags__ = 0;

    __TECMA_VK_SWAPCHAIN_PARAMETERS__ swapchain_par;
    swapchain_par.__flags__ = 0;
    swapchain_par.__p_next__ = nullptr;
    swapchain_par.__is_clipped__ = VK_FALSE;
    swapchain_par.__requested_composite_alpha__ = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

    __TECMA__ app(
        window_par,
        device_par,
        swapchain_par
    );

    return 0;

}