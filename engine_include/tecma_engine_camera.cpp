#include "tecma_engine_camera.hpp"

namespace TecmaEngine   {
    TecmaCamera::TecmaCamera(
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
    )  {
        CameraSettings.TecmaCameraPosition = CameraPosition; 
        CameraSettings.TecmaCameraRotation = {0, 0, 0};
        CameraSettings.TecmaCameraFar = CameraFar;
        CameraSettings.TecmaCameraNear = CameraNear;
        CameraSettings.TecmaCameraFovY = FieldOfViewYAxis;

        CameraUniform.UpdateCameraModelMatrix();
        CameraUniform.UpdateCameraViewMatrix(
            CameraSettings.TecmaCameraPosition,
            CameraSettings.TecmaCameraRotation
        );
        CameraUniform.UpdateCameraProjectionMatrix(
            CameraSettings.TecmaCameraNear,
            CameraSettings.TecmaCameraFar,
            CameraSettings.TecmaCameraAspectRatio,
            CameraSettings.TecmaCameraFovY
        );

        CameraUniformBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            PhysicalDeviceMemoryProperties,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            Indices,
            sizeof(CameraUniform),
            &CameraUniform
        );

    }

    const TecmaCameraSettings &TecmaCamera::GetCameraSettings() const { return CameraSettings; }
    const TecmaCameraUniformBuffer &TecmaCamera::GetCameraUniform() const { return CameraUniform; }
    const TecmaBuffer &TecmaCamera::GetCameraUniformBuffer() const { return CameraUniformBuffer; }

    void TecmaCamera::CleanCameraClass(
        const VkDevice &Device
    )   {
        vkDeviceWaitIdle(
            Device
        );

        CameraUniformBuffer.CleanBufferClass(
            Device
        );

        delete &CameraSettings;

    }

    void TecmaCamera::PushCameraUniformConstant(
        const VkCommandBuffer &Commandbuffer,
        const VkPipelineLayout &PipelineLayout
    )   {
        vkCmdPushConstants(
            Commandbuffer,
            PipelineLayout,
            VK_SHADER_STAGE_VERTEX_BIT,
            0,
            sizeof(CameraUniform),
            &CameraUniform
        );

    }

};