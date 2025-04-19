#ifndef TECMA_ENGINE_DEVICE_HPP
#define TECMA_ENGINE_DEVICE_HPP

#include "tecma_engine_core.hpp"

namespace __TECMA_ENGINE__  {
    class __TECMA_ENGINE_DEVICE__   {
        public:
            __TECMA_ENGINE_DEVICE__(__TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ flags);
            ~__TECMA_ENGINE_DEVICE__();

        private:
            VkDevice __device__;
            
            const __TECMA_ENGINE_DEVICE_PURPOSE_FLAGS__ __device_purpose_flags__;

            //VK_QUEUE_GRAPHICS_BIT
            //VK_QUEUE_COMPUTE_BIT
            //VK_QUEUE_TRANSFER_BIT
            //VK_QUEUE_SPARSE_BINDING_BIT
            //VK_QUEUE_PROTECTED_BIT
            //VK_QUEUE_VIDEO_DECODE_BIT_KHR
            //VK_QUEUE_VIDEO_ENCODE_BIT_KHR
            //VK_QUEUE_OPTICAL_FLOW_BIT_NV
            //VK_QUEUE_MICROMAP_BUILD_BIT_EXT
            //VK_QUEUE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR

            std::optional<VkQueue> _graphics_queue;
            std::optional<VkQueue> _compute_queue;
            std::optional<VkQueue> _transfer_queue;
            std::optional<VkQueue> _sparse_binding_queue;
            std::optional<VkQueue> _protected_queue;
            std::optional<VkQueue> _video_decode_queue;
            std::optional<VkQueue> _video_encode_queue;
            std::optional<VkQueue> _optical_flow_queue;
            std::optional<VkQueue> _micromap_build_queue;
            std::optional<VkQueue> _acceleration_structure_build_queue;

            std::optional<uint32_t> _graphics_queue_index;
            std::optional<uint32_t> _compute_queue_index;
            std::optional<uint32_t> _transfer_queue_index;
            std::optional<uint32_t> _sparse_binding_queue_index;
            std::optional<uint32_t> _protected_queue_index;
            std::optional<uint32_t> _video_decode_queue_index;
            std::optional<uint32_t> _video_encode_queue_index;
            std::optional<uint32_t> _optical_flow_queue_index;
            std::optional<uint32_t> _micromap_build_queue_index;
            std::optional<uint32_t> _acceleration_structure_build_queue_index;

    };

};

/* #include "tecma_engine_window.hpp"

namespace __TECMA_ENGINE__  {
    class tecma_engine_device   {
        public:
            tecma_engine_device(GLFWwindow *_window, VkSurfaceFormatKHR requested_format, VkPresentModeKHR requested_present_mode);

            void create_image_with_info(const VkImageCreateInfo &image_info, VkMemoryPropertyFlags properties, VkImage &image, VkDeviceMemory &image_memory);

        // gety srety i kotlety kurwa jego mac \/

            const VkInstance &get_instance() const;
            const VkSurfaceKHR &get_surface() const;
            const VkPhysicalDevice &get_physical_device() const;
            const VkDevice &get_device() const;
            const VkCommandPool &get_command_pool() const;
            const VkSurfaceCapabilitiesKHR &get_capabilities() const;
            const VkSurfaceFormatKHR &get_format() const;
            const VkPresentModeKHR &get_present_mode() const;
            const VkQueue &get_graphics_queue() const;
            const VkQueue &get_compute_queue() const;
            const VkQueue &get_raytracing_queue() const;
            const VkQueue &get_present_queue() const;
            const uint32_t &get_graphics_index() const;
            const uint32_t &get_compute_index() const;
            const uint32_t &get_raytracing_index() const;
            const uint32_t &get_present_index() const;
            std::vector<uint32_t> get_queue_family_indices();

            void clean_device_class();
            void update_capabilities();
            bool window_gone();

        private:

        // te wazniejsze funkcje \/

            void create_instance();
            void create_surface(GLFWwindow *_window);
            void pick_device();
            void init_physical_device_dependencies(VkSurfaceFormatKHR &requested_format, VkPresentModeKHR &requested_present_mode);
            void init_queue_create_infos();
            void create_device();
            void create_command_pool();

        // funkcje glownie typu wsparcie etc. \/

            bool are_instance_extensions_supported();
            bool are_instance_layers_supported();
            bool are_device_extensions_supported();
            bool are_device_layers_supported();
            bool is_surface_format_available(VkSurfaceFormatKHR &requested_format);
            bool is_present_mode_available(VkPresentModeKHR &requested_present_mode);

            VkInstance _instance = VK_NULL_HANDLE;
            VkSurfaceKHR _surface = VK_NULL_HANDLE;
            VkPhysicalDevice _physical_device = VK_NULL_HANDLE;
            VkPhysicalDeviceProperties _properties;
            VkPhysicalDeviceFeatures _features;
            VkDevice _device = VK_NULL_HANDLE;
            VkCommandPool _command_pool = VK_NULL_HANDLE;
            VkSurfaceCapabilitiesKHR _capabilities;
            VkSurfaceFormatKHR _format;
            VkPresentModeKHR _present_mode;
            VkQueue _graphics_queue = VK_NULL_HANDLE;
            VkQueue _compute_queue = VK_NULL_HANDLE;
            VkQueue _raytracing_queue = VK_NULL_HANDLE;
            VkQueue _present_queue = VK_NULL_HANDLE;
            uint32_t _graphics_index = -1;
            uint32_t _compute_index = -1;
            uint32_t _raytracing_index = -1;
            uint32_t _present_index = -1;

            std::vector<VkDeviceQueueCreateInfo> _queue_create_infos;

            #ifdef NDEBUG
                const bool _validation_layers = false;
            #else
                const bool _validation_layers = true;
                const std::vector<const char*> _required_layers = {VK_INSTANCE_LAYERS};
            #endif

            #if defined(__WIN32) || defined(__WIN64)
                const std::vector<const char*> _instance_extensions = {VK_KHR_WIN32_SURFACE_EXTENSION_NAME, VK_KHR_SURFACE_EXTENSION_NAME}; 
            #elif defined(__linux__)
               const std::vector<const char*> _instance_extensions = {VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_XLIB_SURFACE_EXTENSION_NAME};
            #endif
            
            const std::vector<const char*> _device_extensions = {VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME, VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_DESCRIPTOR_UPDATE_TEMPLATE_EXTENSION_NAME, VK_EXT_DESCRIPTOR_INDEXING_EXTENSION_NAME, VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME};

    };

}; */

#endif