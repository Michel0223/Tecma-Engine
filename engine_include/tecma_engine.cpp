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

        RenderSystem = std::make_unique<TecmaRenderSystem>(
            Device->GetDevice(),
            Device->GetPhysicalDevice(),
            Device->GetSurface(),
            Core->GetSwapchainSupport(),
            Device->GetCommandPool(Device->GetQueueFamilies().GetQueueFamilyIndex(VK_QUEUE_GRAPHICS_BIT)),
            TecmaRenderSystemThreeDimensional,
            Core->GetPhysicalDeviceInformations(),
            Core->GetGraphicsSettings(),
            Device->GetQueueFamilies().GetQueueFamilyIndices()
        );

        RenderSystem->BeginFrame(
            Core->GetSwapchainSupport()
        );

        RenderSystem->EndFrame();

        std::cout << "Iniciated TecmaEngine class with success" << std::endl;

    }

    Tecma::~Tecma() {
        RenderSystem->CleanRenderSystemClass(
            Device->GetDevice()
        );
        Device->CleanUpTecmaDevice();

        RenderSystem.release();
        Device.release();
        Window.release();
        Core.release();

        std::cout << "Destroyed TecmaEngine class with success" << std::endl;

    }

}