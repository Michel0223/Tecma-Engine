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
                const std::vector<uint32_t> &Indices,
                const glm::vec3 CameraPosition,
                const glm::vec3 CameraRotation,
                const float FieldOfViewYAxis,
                const float CameraFar,
                const float CameraNear,
                const float AspectRatio
            );

            const TecmaCameraSettings &GetCameraSettings() const;
            const TecmaCameraUniformBuffer &GetCameraUniform() const;
            const TecmaBuffer &GetCameraUniformBuffer() const;

            void CleanCameraClass(
                const VkDevice &Device
            );

            void RotateLeft();
            void MoveBack();

            void PushCameraUniformConstant(
                const VkCommandBuffer &Commandbuffer,
                const VkPipelineLayout &PipelineLayout
            );

        private:
            TecmaCameraSettings CameraSettings;
            TecmaCameraUniformBuffer CameraUniform;

    };

};

#endif