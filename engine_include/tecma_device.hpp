#ifndef TECMA_DEVICE_HPP
#define TECMA_DEVICE_HPP

#include "tecma_core.hpp"

namespace __TECMA__ {
    class __DEVICE__    {
        public:
            __DEVICE__(
                GLFWwindow* __window__
            );
            ~__DEVICE__();

            const VkInstance &__get_instance__() const;
            const VkPhysicalDevice &__get_physical_device__() const;
            const VkPhysicalDeviceProperties &__get_physical_device_priorities__() const;
            const VkPhysicalDeviceFeatures &__get_physical_device_features__() const;
            const VkSurfaceKHR &__get_surface__() const;
            const VkSurfaceCapabilitiesKHR &__get_surface_capabilities__() const;
            const VkDevice &__get_device__() const;
            const VkCommandPool &__get_command_pool__() const;
            const uint32_t &__get_queue_family_index__() const;
            const VkDeviceQueueCreateInfo &__get_queue_family_create_info__() const;
            const __SWAPCHAIN_SUPPORT__ &__get_swapchain_support__() const;

        private:

            VkInstance __instance__ = VK_NULL_HANDLE;
            VkPhysicalDevice __physical_device__ = VK_NULL_HANDLE;
            VkPhysicalDeviceProperties __physical_device_properties__;
            VkPhysicalDeviceFeatures __physical_device_features__;
            VkDevice __device__ = VK_NULL_HANDLE;
            VkCommandPool __command_pool__ = VK_NULL_HANDLE;
            VkDeviceQueueCreateInfo __queue_family_info__;
            __SWAPCHAIN_SUPPORT__ __support__;
            std::vector<float> priorities;

            void __create_instance__(
                const char** __layers__, 
                uint32_t __layer_count__
            );
            void __pick_device__();
            void __get_queue_family_indices__();
            void __create_surface__(
                GLFWwindow* __window__
            );
            void __create_device__(
                const char** __layers__, 
                uint32_t __layer_count__        
            );
            void __create_command_pool__();

            bool __are_validation_layers_supported__();
            bool __are_instance_extensions_supported__();
            bool __are_device_extensions_supported__();
            void __get_best_present_mode_available__();

            std::vector<const char*> __instance_extensions__ = {
                VK_KHR_XLIB_SURFACE_EXTENSION_NAME,
                VK_KHR_SURFACE_EXTENSION_NAME
            };

            std::vector<const char*> __device_extensions__ = {
                VK_KHR_SWAPCHAIN_EXTENSION_NAME
            };

            #ifdef NDEBUG
                bool __validation_layers_present__ = false;
            #else
                bool __validation_layers_present__ = true;
                std::vector<const char*> __validation_layers__ = { "VK_LAYER_KHRONOS_validation" };
            #endif

    };

};

#endif