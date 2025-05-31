#include "tecma_engine_camera.hpp"

namespace TecmaEngine   {
    TecmaCamera::TecmaCamera(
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

        glfwSetKeyCallback(
            Window,
            ControlCamera
        );

        glfwSetWindowUserPointer(
            Window,
            this
        );

    }

    TecmaCameraSettings &TecmaCamera::GetCameraSettings() { return CameraSettings; }
    const TecmaCameraUniformBuffer &TecmaCamera::GetCameraUniform() const { return CameraUniform; }
    const TecmaCameraControls &TecmaCamera::GetCameraControls() const { return CameraControls; }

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

    void TecmaCamera::ControlCamera(
        GLFWwindow* Window, 
        int Key, 
        int Scancode, 
        int Action, 
        int Mods
    )   {
        TecmaCamera* Camera = static_cast<TecmaCamera*>(glfwGetWindowUserPointer(Window));

        if(Key == Camera->GetCameraControls().GetMoveForward()) {
            Camera->GetCameraSettings().TecmaCameraPosition += 
            glm::vec3{
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                ) * 
                glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                ),

                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                ),

                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin( 
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                ) * 
                glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                )

            };

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

        }
        if(Key == Camera->GetCameraControls().GetMoveBackward()) {
            Camera->GetCameraSettings().TecmaCameraPosition -=  
            glm::vec3{
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                ) * 
                glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                ),
                
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                ),
                
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                ) * 
                glm::cos(
                    glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                )
                
            };

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

        }
        if(Key == Camera->GetCameraControls().GetMoveLeft()) {
            Camera->GetCameraSettings().TecmaCameraPosition -= glm::cross( 
                glm::vec3{
                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    ) * 
                    glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                    ) * 
                    glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    )

                },
                TMA_ENGINE_WORLD_UP
            );

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );
            
        }
        if(Key == Camera->GetCameraControls().GetMoveRight()) {
            Camera->GetCameraSettings().TecmaCameraPosition += glm::cross( 
                glm::vec3{
                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    ) * 
                    glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.y)
                    ) * 
                    glm::cos(
                        glm::radians(Camera->GetCameraSettings().TecmaCameraRotation.x)
                    )

                },
                TMA_ENGINE_WORLD_UP
            );

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

        }
        if(Key == Camera->GetCameraControls().GetMoveDown())    {
            Camera->CameraSettings.TecmaCameraPosition.y -= TMA_ENGINE_CAMERA_MOVEMENT_UNIT;
            
            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

        }
        if(Key == Camera->GetCameraControls().GetMoveUp())    {
            Camera->CameraSettings.TecmaCameraPosition.y += TMA_ENGINE_CAMERA_MOVEMENT_UNIT;
            
            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );
            
        }
        if(Key == Camera->GetCameraControls().GetRotateRight())  {
            Camera->GetCameraSettings().TecmaCameraRotation.y += TMA_ENGINE_CAMERA_ROTATION_UNIT;

            if(
                Camera->GetCameraSettings().TecmaCameraRotation.y > 360.0f
            )
                Camera->GetCameraSettings().TecmaCameraRotation.y = 0.0f;

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

            std::cout << Camera->GetCameraSettings().TecmaCameraRotation.y << std::endl;

        }
        if(Key == Camera->GetCameraControls().GetRotateLeft())  {
            Camera->GetCameraSettings().TecmaCameraRotation.y -= TMA_ENGINE_CAMERA_ROTATION_UNIT;

            if(
                Camera->GetCameraSettings().TecmaCameraRotation.y < 0.0f
            )
                Camera->GetCameraSettings().TecmaCameraRotation.y = 360.0f;

            Camera->CameraUniform.UpdateCameraViewMatrix(
                Camera->CameraSettings.TecmaCameraPosition,
                Camera->CameraSettings.TecmaCameraRotation
            );

            std::cout << Camera->GetCameraSettings().TecmaCameraRotation.y << std::endl;

        }

    }

};