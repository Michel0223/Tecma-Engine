#ifndef TECMA_ENGINE_DEVICE_HPP
#define TECMA_ENGINE_DEVICE_HPP 

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaDevice   {
        public:
            TecmaDevice(
                GLFWwindow* AppWindow,
                const VkApplicationInfo &AppInfo,
                TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
                const std::vector<const char*> &InstanceExtensions,
                const std::vector<const char*> &DeviceExtensions
            );

            void CleanUpTecmaDevice();

            const VkInstance &GetInstance() const;
            const VkSurfaceKHR &GetSurface() const;
            const VkPhysicalDevice &GetPhysicalDevice() const;
            const TecmaVkQueueFamilyDependencies &GetQueueFamilies() const;
            const VkDevice &GetDevice() const;
            const VkCommandPool &GetCommandPool(const uint32_t Index) const;
            

        private:
            VkInstance Instance = VK_NULL_HANDLE;
            VkSurfaceKHR Surface = VK_NULL_HANDLE;
            VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
            TecmaVkQueueFamilyDependencies QueueFamilies;
            VkDevice Device = VK_NULL_HANDLE;
            std::vector<VkCommandPool> CommandPools;

            // main function for device class biaaach

            void CreateInstance(
                const VkApplicationInfo &AppInfo,
                const std::vector<const char*> &InstanceExtensions
            );
            void CreateSurface(
                GLFWwindow* AppWindow
            );
            void PickPhysicalDevice(
                TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations
            );
            void CreateQueueCreateInfos();
            void CreateDevice(
                const TecmaVkPhysicalDeviceInformations &PhysicalDeviceInformations,
                const std::vector<const char*> &DeviceExtensions
            );
            void CreateCommandPools();

            // helper bullshit

            void AreInstanceExtensionsSupported(
                const std::vector<const char*> &InstanceExtensions
            );
            void AreDeviceExtensionsSupported(
                const std::vector<const char*> &DeviceExtensions
            );

    };

};

#endif