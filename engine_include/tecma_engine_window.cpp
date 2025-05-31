#include "tecma_engine_window.hpp"

namespace TecmaEngine   {
    TecmaWindow::TecmaWindow(const char* WindowTitle)  {
        CreateWindow(WindowTitle);

        std::cout << "Created TecmaWindow class with success." << std::endl;

    }


    GLFWwindow* &TecmaWindow::GetWindow() { return Window; }
    const int &TecmaWindow::GetWidth() const { return CurrentWindowWidth; }
    const int &TecmaWindow::GetHeight() const { return CurrentWindowHeight; }

    void TecmaWindow::CleanWindowClass()    {
        glfwDestroyWindow(Window);
        glfwTerminate();

        std::cout << "Destroyed TecmaWindow class with success" << std::endl;

    }

    bool TecmaWindow::WasWindowResized() {
        int FramebufferWidth = 0;
        int FramebufferHeight = 0;

        glfwGetFramebufferSize(
            Window,
            &FramebufferWidth,
            &FramebufferHeight
        );

        if(
            FramebufferWidth != CurrentWindowWidth ||
            FramebufferHeight != CurrentWindowHeight
        )   {
            CurrentWindowWidth = FramebufferWidth;
            CurrentWindowHeight = FramebufferHeight;
            return true;

        }

        return false;

    }

    void TecmaWindow::CreateWindow(
        const char* WindowTitle
    )  {
        if(!glfwInit())
            throw std::runtime_error("failed to initiate GLFW!");

        glfwWindowHint(
            GLFW_CLIENT_API,
            GLFW_NO_API
        );

        Window = glfwCreateWindow(
            TMA_ENGINE_MIN_WINDOW_WIDTH,
            TMA_ENGINE_MIN_WINDOW_HEIGHT,
            WindowTitle,
            nullptr,
            nullptr
        );

        if(!Window)
            throw std::runtime_error("Failed to create GLFW window!");

        CurrentWindowWidth = TMA_ENGINE_MIN_WINDOW_WIDTH;
        CurrentWindowHeight = TMA_ENGINE_MIN_WINDOW_HEIGHT;

        std::cout << "Created GLDWwindow with success." << std::endl;

    }

};