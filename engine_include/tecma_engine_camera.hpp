#ifndef TECMA_ENGINE_CAMERA_HPP
#define TECMA_ENGINE_CAMERA_HPP

#include "tecma_engine_buffer.hpp"

namespace TecmaEngine   {
    class TecmaCamera  {
        public:
            TecmaCamera(
                const VkDevice &Device,
                const VkPhysicalDevice &PhysicalDevice,
                const VkPhysicalDeviceMemoryProperties &PhysicalDeviceMemoryProperties,
                GLFWwindow* &Window,
                const std::vector<uint32_t> &Indices,
                const glm::vec3 CameraPosition,
                const glm::vec3 CameraRotation,
                const float FieldOfViewYAxis,
                const float CameraFar,
                const float CameraNear,
                const float AspectRatio
            );

            TecmaCameraSettings &GetCameraSettings();
            const TecmaCameraUniformBuffer &GetCameraUniform() const;
            const TecmaCameraControls &GetCameraControls() const;

            void CleanCameraClass(
                const VkDevice &Device
            );

            void PushCameraUniformConstant(
                const VkCommandBuffer &Commandbuffer,
                const VkPipelineLayout &PipelineLayout
            );

            void ControlCamera();

        private:
            GLFWwindow &CameraWindow;

            TecmaCameraSettings CameraSettings;
            TecmaCameraControls CameraControls;
            TecmaCameraUniformBuffer CameraUniform;

    };

};

#endif