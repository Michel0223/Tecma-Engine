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
                const std::vector<uint32_t> &Indices,
                const std::string &MainPipelineShadersPath
            );

            void CleanRenderSystemClass(
                const VkDevice &Device
            );

            void RenderFrame(
                const VkDevice &Device,
                const VkQueue &BaseRenderQueue,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );

        private:
            std::vector<VkCommandBuffer> Commandbuffers;

            std::unique_ptr<TecmaSwapchain> Swapchain = nullptr;
            std::unique_ptr<TecmaPipeline> MainPipeline = nullptr;

            uint32_t CurrentFrameIndex;

            VkViewport CurrentViewport;
            VkRect2D CurrentScissor;

            void AllocateCommandbuffers(
                const VkDevice &Device,
                const VkCommandPool &CommandPool,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );
            void SubmitCommandbuffer(
                const VkDevice &Device,
                const VkQueue &Queue,
                const VkCommandBuffer &Commandbuffer,
                const uint32_t &CurrentFrameIndex
            );

            void BeginFrame(
                const VkDevice &Device,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );

            void EndFrame(
                const VkDevice &Device,
                const VkQueue &Queue
            );

    };

};

#endif