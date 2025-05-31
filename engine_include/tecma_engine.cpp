#include "tecma_engine.hpp"

namespace TecmaEngine   {
    Tecma::Tecma(
        uint32_t AppMajorVersion,
        uint32_t AppMinorVersion,
        uint32_t AppPatchVersion,
        const std::string &AppName
    )  {
        Core = std::make_unique<TecmaCore>(
            AppMajorVersion,
            AppMinorVersion,
            AppPatchVersion,
            AppName
        );

        Window = std::make_unique<TecmaWindow>(
            Core->GetApplicationInfo().pApplicationName
        );

        Device = std::make_unique<TecmaDevice>(
            Window->GetWindow(),
            Core->GetApplicationInfo(),
            Core->GetPhysicalDeviceInformations(),    
            Core->GetInstanceExtensions(),
            Core->GetDeviceExtensions()
        );

        Core->InitVulkanDependencies(
            Device->GetInstance(),
            Device->GetDevice()
        );

        Core->InitSwapchainSupport(
            Device->GetPhysicalDevice(),
            Device->GetSurface()
        );

        const std::string MainPipelineShadersPath = "/home/michel0223/Pulpit/Tecma Engine/shaders/Main";

        RenderSystem = std::make_unique<TecmaRenderSystem>(
            Device->GetDevice(),
            Device->GetPhysicalDevice(),
            Device->GetSurface(),
            Core->GetSwapchainSupport(),
            Device->GetCommandPool(Device->GetQueueFamilies().GetQueueFamilyIndex(VK_QUEUE_GRAPHICS_BIT)),
            TecmaRenderSystemThreeDimensional,
            Core->GetPhysicalDeviceInformations(),
            Core->GetGraphicsSettings(),
            Device->GetQueueFamilies().GetQueueFamilyIndices(),
            MainPipelineShadersPath,
            Window->GetWindow()
        
        );

        std::cout << "Iniciated TecmaEngine class with success" << std::endl;

    }

    Tecma::~Tecma() {
        RenderSystem->CleanRenderSystemClass(
            Device->GetDevice()
        );
        Device->CleanUpTecmaDevice();
        Window->CleanWindowClass();

        RenderSystem.release();
        Device.release();
        Window.release();
        Core.release();

        std::cout << "Destroyed TecmaEngine class with success" << std::endl;

    }

    void Tecma::RunApplication()   {
        while(TecmaEngineRunning)   {
            glfwPollEvents();

            if(
                glfwWindowShouldClose(Window->GetWindow())
            )  TecmaEngineRunning = false;

            RenderSystem->RenderFrame(
                Device->GetDevice(),
                Device->GetQueueFamilies().GetQueue(
                    TMA_ENGINE_GRAPHICS_QUEUE_FAMILIES, 
                    TMA_ENGINE_GRAPHICS_QUEUE_BASE_RENDER_INDEX
                ),
                Device->GetPhysicalDevice(),
                Device->GetSurface(),
                Core->GetGraphicsSettings(),
                Core->GetPhysicalDeviceInformations().PhysicalDeviceMemoryProperties,
                Core->GetSwapchainSupport(),
                Device->GetQueueFamilies().GetQueueFamilyIndices()
            );

        }

    }

}