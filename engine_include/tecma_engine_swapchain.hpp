#ifndef TECMA_ENGINE_SWAPCHAIN_HPP
#define TECMA_ENGINE_SWAPCHAIN_HPP

#include "tecma_engine_core.hpp"

namespace __TECMA_ENGINE__  {
    class __TECMA_ENGINE_SWAPCHAIN__    {
        public:
            __TECMA_ENGINE_SWAPCHAIN__(__TECMA_VK_SWAPCHAIN_PARAMETERS__ _swapchain_parameters);

            __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ &__get_swapchain_components__();

        private:
            __TECMA_VK_SWAPCHAIN_CREATION_COMPONENTS__ __swapchain_components__;

    };

};

/*

#include "tecma_engine_device.hpp"

namespace __TECMA_ENGINE__  {
    class tecma_engine_swapchain    {
        public:
            tecma_engine_swapchain(std::unique_ptr<tecma_engine_device> &_device);

            static constexpr int MAX_FRAME_IN_FLIGHT = 2;

            void clean_swapchain_class(std::unique_ptr<tecma_engine_device> &_device);

            VkResult submit_command_buffers(std::unique_ptr<tecma_engine_device> &_device, const VkCommandBuffer *buffers, uint32_t *image_index);
            VkResult acquire_next_swapchain_image(std::unique_ptr<tecma_engine_device> &_device, uint32_t *image_index);
            const VkSwapchainKHR &get_swapchain() const;
            const VkRenderPass &get_renderpass() const;
            const VkFramebuffer &get_framebuffer(int index) const;
            int get_image_count();
            void recreate_swapchain(std::unique_ptr<tecma_engine_device> &_device);

        private:
            VkFormat find_depth_format(std::unique_ptr<tecma_engine_device> &_device, std::vector<VkFormat> depth_formats, VkImageTiling tiling, VkFormatFeatureFlags features);
            void create_image_views(std::unique_ptr<tecma_engine_device> &_device);
            void create_swapchain(std::unique_ptr<tecma_engine_device> &_device);
            void create_renderpass(std::unique_ptr<tecma_engine_device> &_device);
            void create_framebuffers(std::unique_ptr<tecma_engine_device> &_device);
            void create_depth_resources(std::unique_ptr<tecma_engine_device> &_device);
            void create_sync_objects(std::unique_ptr<tecma_engine_device> &_device);

            VkSwapchainKHR _swapchain;
            VkRenderPass _renderpass;
            std::vector<VkFramebuffer> _framebuffers;

            std::vector<VkImage> swapchain_images;
            std::vector<VkImageView> swapchain_images_views;
            std::vector<VkImage> depth_images;
            std::vector<VkImageView> depth_images_views;
            std::vector<VkDeviceMemory> depth_images_memory;
            VkFormat depth_format;

            std::vector<VkSemaphore> image_available_semaphores;
            std::vector<VkSemaphore> render_finished_semaphores;
            std::vector<VkFence> fences_in_flight;
            std::vector<VkFence> images_in_flight;

            size_t current_frame = 0;

    };

}*/

#endif
