#ifndef TECMA_ENGINE_SWAPCHAIN_HPP
#define TECMA_ENGINE_SWAPCHAIN_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaSwapchain    {
        public:
            TecmaSwapchain(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkSurfaceKHR &Surface,
                const TecmaVkSwapchainSupport &SwapchainSupport,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
                const std::vector<uint32_t> &Indices
            );

            const VkSwapchainKHR &GetSwapchain() const;
            const VkRenderPass &GetRenderPass() const;
            const std::vector<VkFramebuffer> &GetFramebuffers() const;
            const VkFramebuffer &GetCurrentFramebuffer() const;

            void CleanTecmaSwapchainClass(
                const VkDevice &Device
            );

            const VkResult AcquireNextSwaochainImage(
                const VkDevice &Device,
                const uint32_t &CurrentFrameIndex
            );

            void SubmitCommandbuffer(
                const VkDevice &Device,
                const VkQueue &Queue,
                const VkCommandBuffer &Commandbuffer,
                const uint32_t &CurrentFrameIndex
            );

            const VkResult PresentQueue(
                const VkDevice &Device,
                const VkQueue &Queue,
                const uint32_t &CurrentFrameIndex
            );

            void PipelineBarrier(
                const VkDevice &Device,
                const VkCommandBuffer &Commandbuffer
            );

            void RecreateSwapchain(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkSurfaceKHR &Surface,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceMemoryProperties &MemoryProperties,
                TecmaVkSwapchainSupport &SwapchainSupport,
                const std::vector<uint32_t> &Indices
            );

        private:
            VkSwapchainKHR Swapchain;
            VkRenderPass RenderPass;
            std::vector<VkImage> SwapchainImages;
            std::vector<VkImageView> SwapchainImagesViews;
            std::vector<VkImage> DepthImages;
            std::vector<VkDeviceMemory> DepthImagesMemory;
            std::vector<VkImageView> DepthImagesViews;
            std::vector<VkFence> FencesInFlight;
            std::vector<VkFence> ImagesInFlight;
            std::vector<VkSemaphore> ImageAvailableSemaphores;
            std::vector<VkSemaphore> RenderFinishedSemaphores;
            std::vector<VkFramebuffer> Framebuffers;

            uint32_t CurrentImageIndex;

            void CreateSwapchain(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkSurfaceKHR &Surface,
                const TecmaVkSwapchainSupport &SwapchainSupport,
                const std::vector<uint32_t> &Indices
            );
            void CreateSwapchainImagesViews(
                const VkDevice &Device
            );
            void CreateRenderPass(
                const VkDevice &Device,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );
            void CreateSynchronizationObjects(
                const VkDevice &Device
            );
            void CreateDepthResources(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const TecmaVkSwapchainSupport &SwapchainSupport,
                const TecmaGraphicsSettings &GraphicsSettings,
                const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
                const std::vector<uint32_t> &Indices
            );
            void CreateFramebuffers(
                const VkDevice &Device,
                const TecmaVkSwapchainSupport &SwapchainSupport
            );

    };

};

#endif