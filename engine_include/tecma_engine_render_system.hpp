#ifndef TECMA_ENGINE_RENDER_SYSTEM_HPP
#define TECMA_ENGINE_RENDER_SYSTEM_HPP

#include "tecma_engine_swapchain.hpp"
#include "tecma_engine_pipeline.hpp"

namespace TecmaEngine   {
    class TecmaRenderSystem {
        public:
            TecmaRenderSystem(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkSurfaceKHR &Surface,
                const TecmaVkSwapchainSupport &SwapchainSupport,
                const VkCommandPool &MainGraphicsCommandPool,
                const TecmaRenderSystemTypeFlags RenderSystemTypeFlags,
                const TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
                const TecmaGraphicsSettings &GraphicsSettings,
                const std::vector<uint32_t> &Indices
            );

            void CleanRenderSystemClass(
                const VkDevice &Device
            );

            void BeginFrame(
                const TecmaVkSwapchainSupport &SwapchainSupport
            );

            void EndFrame();

        private:
            std::vector<VkCommandBuffer> Commandbuffers;

            TecmaPipeline MainPipeline;
            TecmaSwapchain Swapchain;

            const std::string MainPipelineShadersPath;

            uint32_t CurrentFrameIndex;

            void AllocateCommandbuffers(
                const VkDevice &Device,
                const VkCommandPool &CommandPool,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );
            void SubmitCommandbuffers(
                const VkDevice &Device,
                const VkQueue &Queue
            );

    };

};

#endif