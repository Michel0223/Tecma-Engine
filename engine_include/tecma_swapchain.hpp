#ifndef TECMA_SWAPCHAIN_HPP
#define TECMA_SWAPCHAIN_HPP

#include "tecma_core.hpp"

namespace __TECMA__ {
    class __SWAPCHAIN__ {
        public:
            __SWAPCHAIN__(
                const VkDevice &__device__, 
                const __SWAPCHAIN_SUPPORT__ &__support__
            );
            ~__SWAPCHAIN__();

            const VkSwapchainKHR &__get_swapchain__() const;
            const VkRenderPass &__get_render_pass__() const;
            const VkFramebuffer &__get_frame_buffer__(uint32_t index) const;

        private:
            VkSwapchainKHR __swapchain__;
            VkRenderPass __render_pass__;
            std::vector<VkFramebuffer> __frame_buffers__;
            std::vector<VkImage> __swapchain_images__;
            std::vector<VkImageView> __swapchain_images_views__;
            std::vector<VkImage> __depth_images__;
            std::vector<VkDeviceMemory> __depth_images_memory__;
            std::vector<VkImageView> __depth_images_views__;
            std::vector<VkSemaphore> __image_available_semaphores__;
            std::vector<VkSemaphore> __render_finished_semaphores__;
            std::vector<VkFence> __fences_in_flight__;
            std::vector<VkFence> __images_in_flight__;

            void __create_swapchain__(
                const VkDevice &__device__, 
                const __SWAPCHAIN_SUPPORT__ &__support__
            );
            void __create_swapchain_images_views__(
                const VkDevice &__device__,
                const __SWAPCHAIN_SUPPORT__ &__support__
            );
            void __create_render_pass__(
                const VkDevice &__device__,
                const __SWAPCHAIN_SUPPORT__ &__support__
            );
            void __create_synchronization_objects__(
                const VkDevice &__device__
            );
            void __create_depth_resources__(
                const VkDevice &__device__,
                const __SWAPCHAIN_SUPPORT__ &__support__
            );
            void __create_frame_buffer__(
                const VkDevice &__device__,
                const __SWAPCHAIN_SUPPORT__ &__support__
            );

            // help and shit

            VkCompositeAlphaFlagBitsKHR __get_supported_composite_alpha__(VkCompositeAlphaFlagsKHR __flags__);

    };

}

#endif