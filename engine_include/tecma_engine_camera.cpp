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
    )   :
        CameraWindow(*Window)   
    {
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

    void TecmaCamera::ControlCamera()   {
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveForward()) 
            == 
            GLFW_PRESS
        ) {
            CameraSettings.TecmaCameraPosition += 
            glm::vec3{
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                ) * 
                glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.y)
                ),

                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                ),

                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin( 
                    glm::radians(CameraSettings.TecmaCameraRotation.y)
                ) * 
                glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                )

            };

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveBackward()) 
            == 
            GLFW_PRESS
        ) {
            CameraSettings.TecmaCameraPosition -=  
            glm::vec3{
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                ) * 
                glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.y)
                ),
                
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                ),
                
                TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                    glm::radians(CameraSettings.TecmaCameraRotation.y)
                ) * 
                glm::cos(
                    glm::radians(CameraSettings.TecmaCameraRotation.x)
                )
                
            };

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveLeft()) 
            == 
            GLFW_PRESS
        ) {
            CameraSettings.TecmaCameraPosition -= glm::cross( 
                glm::vec3{
                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    ) * 
                    glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.y)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(CameraSettings.TecmaCameraRotation.y)
                    ) * 
                    glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    )

                },
                TMA_ENGINE_WORLD_UP
            );

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );
            
        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveRight()) 
            == 
            GLFW_PRESS
        ) {
            CameraSettings.TecmaCameraPosition += glm::cross( 
                glm::vec3{
                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    ) * 
                    glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.y)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    ),

                    TMA_ENGINE_CAMERA_MOVEMENT_UNIT * glm::sin(
                        glm::radians(CameraSettings.TecmaCameraRotation.y)
                    ) * 
                    glm::cos(
                        glm::radians(CameraSettings.TecmaCameraRotation.x)
                    )

                },
                TMA_ENGINE_WORLD_UP
            );

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveDown()) 
            == 
            GLFW_PRESS
        )    {
            CameraSettings.TecmaCameraPosition.y -= TMA_ENGINE_CAMERA_MOVEMENT_UNIT;
            
            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetMoveUp()) 
            == 
            GLFW_PRESS
        )    {
            CameraSettings.TecmaCameraPosition.y += TMA_ENGINE_CAMERA_MOVEMENT_UNIT;
            
            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );
            
        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetRotateRight()) 
            == 
            GLFW_PRESS
        )  {
            CameraSettings.TecmaCameraRotation.y += TMA_ENGINE_CAMERA_ROTATION_UNIT;

            if(
                CameraSettings.TecmaCameraRotation.y > 360.0f
            )
                CameraSettings.TecmaCameraRotation.y = 0.0f;

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }
        if(
            glfwGetKey(&CameraWindow, CameraControls.GetRotateLeft()) 
            == 
            GLFW_PRESS
        )  {
            CameraSettings.TecmaCameraRotation.y -= TMA_ENGINE_CAMERA_ROTATION_UNIT;

            if(
                CameraSettings.TecmaCameraRotation.y < 0.0f
            )
                CameraSettings.TecmaCameraRotation.y = 360.0f;

            CameraUniform.UpdateCameraViewMatrix(
                CameraSettings.TecmaCameraPosition,
                CameraSettings.TecmaCameraRotation
            );

        }

    }

};