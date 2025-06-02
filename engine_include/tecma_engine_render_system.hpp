#ifndef TECMA_ENGINE_RENDER_SYSTEM_HPP
#define TECMA_ENGINE_RENDER_SYSTEM_HPP

#include "tecma_engine_swapchain.hpp"
#include "tecma_engine_pipeline.hpp"
#include "tecma_engine_camera.hpp"
#include "tecma_engine_model.hpp"
#include "tecma_engine_texture.hpp"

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
                const std::string &MainPipelineShadersPath,
                GLFWwindow* &Window
            );

            void CleanRenderSystemClass(
                const VkDevice &Device
            );

            void RenderFrame(
                const VkDevice &Device,
                const VkQueue &BaseRenderQueue,
                const VkPhysicalDevice &PhysicalDevice,
                const VkSurfaceKHR &Surface,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceMemoryProperties &MemoryProperties,
                TecmaVkSwapchainSupport &SwapchainSupport,
                const std::vector<uint32_t> &Indices
            );

        private:
            std::vector<VkCommandBuffer> Commandbuffers;

            std::unique_ptr<TecmaSwapchain> Swapchain = nullptr;
            std::unique_ptr<TecmaPipeline> MainPipeline = nullptr;

            TecmaCamera* Player;
            TecmaModel* Model;
            TecmaTexture* Texture;

            uint32_t CurrentFrameIndex = 0;
            VkResult FrameResult = VK_SUCCESS;

            VkViewport CurrentViewport;
            VkRect2D CurrentScissor;

            void UpdateViewportAndScissor(
                const TecmaVkSwapchainSupport &SwapchainSupport
            );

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