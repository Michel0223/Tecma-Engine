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
        CameraSettings.TecmaCameraAspectRatio = AspectRatio;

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

    }

    const TecmaCameraSettings &TecmaCamera::GetCameraSettings() const { return CameraSettings; }
    const TecmaCameraUniformBuffer &TecmaCamera::GetCameraUniform() const { return CameraUniform; }

    void TecmaCamera::CleanCameraClass(
        const VkDevice &Device
    )   {
        vkDeviceWaitIdle(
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

    void TecmaCamera::RotateLeft()   {
        if(CameraSettings.TecmaCameraRotation.x + 0.1f > 360.0f)   
            CameraSettings.TecmaCameraRotation.x = 0.0f;
        else
            CameraSettings.TecmaCameraRotation.x += 0.1f;

        CameraUniform.UpdateCameraViewMatrix(
            CameraSettings.TecmaCameraPosition,
            CameraSettings.TecmaCameraRotation
            
        );

    }

    void TecmaCamera::MoveBack()    {
        CameraSettings.TecmaCameraPosition -= 0.001f;
        
        CameraUniform.UpdateCameraViewMatrix(
            CameraSettings.TecmaCameraPosition,
            CameraSettings.TecmaCameraRotation
            
        );

    }

};