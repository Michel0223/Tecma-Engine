#include "tecma_engine_status_messenger.hpp"

namespace tecma_engine {
    // sekcja vulkana

    namespace tecma_engine_status_messenger {
        PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR = nullptr;

        // utworz structa ze wszystkimi mozliwymi wiadomosciami

/*

             static constexpr const char* VkEvent_CMD_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkEvent                              ] : ";
    
*/

        struct tecma_engine_messenger_status_messages {
            // Selcka komunikatów dla vulkana
            
            // sekcja created check
       
            static constexpr const char* VkInstance_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkInstance                             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDevice_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDevice                               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSemaphore_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSemaphore                            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkCommandPool_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkCommandPool                          ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkCommandBuffer_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkCommandBuffer                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkFence_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkFence                                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkEvent_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkEvent                                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkQueryPool_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkQueryPool                                    ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkBuffer_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBuffer                               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkBufferView_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBufferView                           ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImage_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImage                                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageView_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageView                            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkShaderModule_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkShaderModule                         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkPipelineCache_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkPipelineCache                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkPipelineLayout_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkPipelineLayout                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkRenderPass_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkRenderPass                           ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkPipeline_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkPipeline                             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorSetLayout_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorSetLayout                  ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSampler_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSampler                              ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorPool_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorPool                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorSet_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorSet                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkFramebuffer_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkFramebuffer                          ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSwapchainKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSwapchainKHR                         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageView_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageView                            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSurfaceKHR                           ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSharedSwapchainsKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSharedSwapchainsKHR                  ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDisplayModeKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDisplayModeKHR                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDisplayPlaneSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDisplayPlaneSurfaceKHR               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDebugReportCallbackEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDebugReportCallbackEXT               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDebugUtilsMessengerEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDebugUtilsMessengerEXT               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkAndroidSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkAndroidSurfaceKHR                    ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkWin32SurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkWin32SurfaceKHR                      ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkXcbSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkXcbSurfaceKHR                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkXlibSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkXlibSurfaceKHR                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkWaylandSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkWaylandSurfaceKHR                    ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkMirSurfaceKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkMirSurfaceKHR                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkMetalSurfaceEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkMetalSurfaceEXT                      ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkValidationCacheEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkValidationCacheEXT                   ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkVideoSessionKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVideoSessionKHR                      ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkVideoSessionParametersKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVideoSessionParametersKHR            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkCuModuleNVX_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkCuModuleNVX                          ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkCuFunctionNVX_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkCuFunctionNVX                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkIndirectCommandsLayoutNV_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkIndirectCommandsLayoutNV             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkPrivateDataSlotEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkPrivateDataSlotEXT                   ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkShaderModuleEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkShaderModuleEXT                      ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageViewEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageViewEXT                         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageEXT_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageEXT                             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkAccelerationStructureKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkAccelerationStructureKHR             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkRayTracingPipelineKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkRayTracingPipelineKHR                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkRayTracingShaderGroupKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkRayTracingShaderGroupKHR             ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkBufferCollectionFUCHSIA_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBufferCollectionFUCHSIA              ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSamplerYcbcrConversionKHR_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkSamplerYcbcrConversionKHR            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDeviceMemory_CREATED = "\033[38;2;0;255;223m[ \033[38;2;0;255;0mCREATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDeviceMemory                         ] \033[38;2;34;42;121m: ";                
            
            // sekcja binded check

            static constexpr const char* VkBufferMemory_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBufferMemory                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageMemory_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageMemory                         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkBufferMemory2_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBufferMemory2                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageMemory2_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageMemory2                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkBufferMemory2KHR_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkBufferMemory2KHR                    ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkImageMemory2KHR_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkImageMemory2KHR                     ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkAccelerationStructureMemoryKHR_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkAccelerationStructureMemoryKHR      ] \033[38;2;34;42;121m: "; 
            static constexpr const char* VkVideoSessionMemoryKHR_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVideoSessionMemoryKHR               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkOpticalFlowSessionImageNV_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkOpticalFlowSessionImageNV           ] \033[38;2;34;42;121m: ";
        
            // sekcja cmd binded check

            static constexpr const char* VkPipeline_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkPipeline                            ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorSets_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorSets                      ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkIndexBuffer_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkIndexBuffer                         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkVertexBuffers_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVertexBuffers                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkTransformFeedbackBuffersEXT_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkTransformFeedbackBuffersEXT         ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkShadingRateImageNV_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkShadingRateImageNV                  ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkVertexBuffers2EXT_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVertexBuffers2EXT                   ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkInvocationMaskHUAWEI_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkInvocationMaskHUAWEI                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorBufferEmbeddedSamplersEXT_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorBufferEmbeddedSamplersEXT ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorBuffersEXT_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkDescriptorBuffersEXT                ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkIndexBuffer2KHR_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkIndexBuffer2KHR                     ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkVertexBuffers2KHR_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkVertexBuffers2KHR                   ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkShadersEXT_CMD_BINDED = "\033[38;2;0;255;223m[ \033[38;2;0;0;255mBINDED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: 033[38;2;0;255;223m[ VkShadersEXT                          ] \033[38;2;34;42;121m: ";
                    
            // sekcja allocated check

            static constexpr const char* VkCommandBuffer_ALLOCATED = "\033[38;2;0;255;223m[ \033[38;2;255;165;0mALLOCATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkCommandBuffer                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDescriptorSet_ALLOCATED = "\033[38;2;0;255;223m[ \033[38;2;255;165;0mALLOCATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDescriptorSet                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDeviceMemory_ALLOCATED = "\033[38;2;0;255;223m[ \033[38;2;255;165;0mALLOCATED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDeviceMemory                        ] \033[38;2;34;42;121m: ";    

            // sekcja mapped check

            static constexpr const char* VkDeviceMemory_MAPPED = "\033[38;2;0;255;223m[ \033[38;2;100;0;66mMAPPED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDeviceMemory                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDeviceMemory2_MAPPED = "\033[38;2;0;255;223m[ \033[38;2;100;0;66mMAPPED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDeviceMemory2                       ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDeviceMemory2KHR_MAPPED = "\033[38;2;0;255;223m[ \033[38;2;100;0;66mMAPPED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDeviceMemory2KHR                    ] \033[38;2;34;42;121m: ";        

            // sekcja waited

            static constexpr const char* VkFence_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkFence                               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSemaphores_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkSemaphores                          ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkQueue_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkQueue                               ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkDevice_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkDevice                              ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkWaitSemaphoresKHR_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkWaitSemaphoresKHR                   ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSwapchaimKHR_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkSwapchaimKHR                        ] \033[38;2;34;42;121m: ";
            static constexpr const char* VkSwapchainInfoKHR_WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: [ VkSwapchainInfoKHR                    ] \033[38;2;34;42;121m: ";
                    
            // sekcja cmd waited
        
            static constexpr const char* WAITED = "\033[38;2;0;255;223m[ \033[38;2;206;0;137mWAITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // rozowy


            // sekcja begun

            static constexpr const char* BEGUN = "\033[38;2;0;255;223m[ \033[38;2;255;255;255mBEGUN\t\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // bialy
            
            // sekcja ended

            static constexpr const char* ENDED = "\033[38;2;0;255;223m[ \033[38;2;154;154;154mENDED\t\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";       // jasny szary
            
            // sekcja reseted
            
            static constexpr const char* RESETED = "\033[38;2;0;255;223m[ \033[38;2;0;104;111mRESETED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";     // ala morska zielen                            
            
            // sekcja cmd reseted
            
            // sekcja submited

            static constexpr const char* SUBMITED = "\033[38;2;0;255;223m[ \033[38;2;125;0;0mSUBMITED\t\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";                         // ala kurwa ciemny czerwony
            
            // sekcja presented
            
            static constexpr const char* PRESENTED = "\033[38;2;0;255;223m[ \033[38;2;129;203;0mPRESENTED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: "; // ala kurwa jasny zielony nie wiem kurwa jebac to w pizdu do kurwy zajebanej sobie zmiencie jak wam sie chuje zajebane nie podoba
            
            // sekcja destroyed
            
            static constexpr const char* DESTROYED = "\033[38;2;0;255;223m[ \033[38;2;255;0;0mDESTROYED\t\033[38;2;0;255;223m] \033[38;2;34;42;121m: ";   //czerwony

        };

        struct tecma_engine_messenger_status_types {
            // sekcja vulkana

            static constexpr const char* _VK_QUEUE = "[ VkQueue\t\t\t\t\t]";                 
            static constexpr const char* _VK_EVENT = "[ VkEvent\t\t\t\t\t]";                 
            static constexpr const char* _VK_FENCE = "[ VkFence\t\t\t\t\t]";                 
            static constexpr const char* _VK_IMAGE = "[ VkImage\t\t\t\t\t]";                                   
            static constexpr const char* _VK_DEVICE = "[ VkDevice\t\t\t\t]";                
            static constexpr const char* _VK_BUFFER = "[ VkBuffer\t\t\t\t]";                
            static constexpr const char* _VK_SAMPLER = "[ VkSampler\t\t\t\t]";               
            static constexpr const char* _VK_INSTANCE = "[ VkInstance\t\t\t\t]";              
            static constexpr const char* _VK_PIPELINE = "[ VkPipeline\t\t\t\t]";              
            static constexpr const char* _VK_IMAGE_VIEW = "[ VkImageView\t\t\t\t]";             
            static constexpr const char* _VK_SEMAPHORE = "[ VkSemaphore\t\t\t\t]";             
            static constexpr const char* _VK_QUERY_POOL = "[ VkQueryPool\t\t\t\t]";             
            static constexpr const char* _VK_RENDER_PASS = "[ VkRenderPass\t\t\t]";            
            static constexpr const char* _VK_BUFFER_VIEW = "[ VkBufferView\t\t\t]";            
            static constexpr const char* _VK_SURFACE_KHR = "[ VkSurfaceKHR\t\t\t]";            
            static constexpr const char* _VK_COMMAND_POOL = "[ VkCommandPool\t\t\t]";           
            static constexpr const char* _VK_FRAME_BUFFER = "[ VkFramebuffer\t\t\t]";           
            static constexpr const char* _VK_SWAPCHAIN_KHR = "[ VkSwapchainKHR\t\t\t]";          
            static constexpr const char* _VK_SHADER_MODULE = "[ VkShaderModule\t\t\t]";          
            static constexpr const char* _VK_DEVICE_MEMORY = "[ VkDeviceMemory\t\t\t]";          
            static constexpr const char* _VK_DESCRIPTOR_SET = "[ VkDescriptorSet\t\t\t]";         
            static constexpr const char* _VK_COMMAND_BUFFER = "[ VkCommandBuffer\t\t\t]";         
            static constexpr const char* _VK_PIPELINE_CACHE = "[ VkPipelineCache\t\t\t]";         
            static constexpr const char* _VK_DESCRIPTOR_POOL = "[ VkDescripotPool\t\t\t]";         
            static constexpr const char* _VK_PHYSICAL_DEVICE = "[ VkPhysicalDevice\t\t]";        
            static constexpr const char* _VK_PIPELINE_LAYOUT = "[ VkPipelineLayout\t\t]";        
            static constexpr const char* _VK_DESCRIPTOR_SET_LAYOUT = "[ VkDescriptorSetLayout\t]";   

        };

        tecma_engine_messenger_status_messages STATUS_MESSENGER_MESSAGES;
        tecma_engine_messenger_status_types STATUS_MESSENGER_TYPES;

    }

    void tecma_engine_status_messenger::vulkan_component_status(void *vk_pointer, VkResult result, VkObjectType type, VkFunctionMode mode)    {
        const std::string status_message = get_final_vk_status_message(recognize_vk_function_mode(mode), recognize_vk_object_type(type), recognize_vk_result(result), vk_pointer);

        if(result == VK_SUCCESS)
            std::cout << status_message;
        else
            throw std::runtime_error(status_message.c_str());

    }

    inline const std::string tecma_engine_status_messenger::recognize_vk_object_type(VkObjectType type) {
        switch (type) {
            case VK_OBJECT_TYPE_INSTANCE: return "VK_OBJECT_TYPE_INSTANCE";
            case VK_OBJECT_TYPE_PHYSICAL_DEVICE: return "VK_OBJECT_TYPE_PHYSICAL_DEVICE";
            case VK_OBJECT_TYPE_DEVICE: return "VK_OBJECT_TYPE_DEVICE";
            case VK_OBJECT_TYPE_QUEUE: return "VK_OBJECT_TYPE_QUEUE";
            case VK_OBJECT_TYPE_SEMAPHORE: return "VK_OBJECT_TYPE_SEMAPHORE";
            case VK_OBJECT_TYPE_COMMAND_BUFFER: return "VK_OBJECT_TYPE_COMMAND_BUFFER";
            case VK_OBJECT_TYPE_FENCE: return "VK_OBJECT_TYPE_FENCE";
            case VK_OBJECT_TYPE_DEVICE_MEMORY: return "VK_OBJECT_TYPE_DEVICE_MEMORY";
            case VK_OBJECT_TYPE_BUFFER: return "VK_OBJECT_TYPE_BUFFER";
            case VK_OBJECT_TYPE_IMAGE: return "VK_OBJECT_TYPE_IMAGE";
            case VK_OBJECT_TYPE_EVENT: return "VK_OBJECT_TYPE_EVENT";
            case VK_OBJECT_TYPE_QUERY_POOL: return "VK_OBJECT_TYPE_QUERY_POOL";
            case VK_OBJECT_TYPE_BUFFER_VIEW: return "VK_OBJECT_TYPE_BUFFER_VIEW";
            case VK_OBJECT_TYPE_IMAGE_VIEW: return "VK_OBJECT_TYPE_IMAGE_VIEW";
            case VK_OBJECT_TYPE_SHADER_MODULE: return "VK_OBJECT_TYPE_SHADER_MODULE";
            case VK_OBJECT_TYPE_PIPELINE_CACHE: return "VK_OBJECT_TYPE_PIPELINE_CACHE";
            case VK_OBJECT_TYPE_PIPELINE_LAYOUT: return "VK_OBJECT_TYPE_PIPELINE_LAYOUT";
            case VK_OBJECT_TYPE_RENDER_PASS: return "VK_OBJECT_TYPE_RENDER_PASS";
            case VK_OBJECT_TYPE_PIPELINE: return "VK_OBJECT_TYPE_PIPELINE";
            case VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT: return "VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT";
            case VK_OBJECT_TYPE_SAMPLER: return "VK_OBJECT_TYPE_SAMPLER";
            case VK_OBJECT_TYPE_DESCRIPTOR_POOL: return "VK_OBJECT_TYPE_DESCRIPTOR_POOL";
            case VK_OBJECT_TYPE_DESCRIPTOR_SET: return "VK_OBJECT_TYPE_DESCRIPTOR_SET";
            case VK_OBJECT_TYPE_FRAMEBUFFER: return "VK_OBJECT_TYPE_FRAMEBUFFER";
            case VK_OBJECT_TYPE_COMMAND_POOL: return "VK_OBJECT_TYPE_COMMAND_POOL";
            case VK_OBJECT_TYPE_SURFACE_KHR: return "VK_OBJECT_TYPE_SURFACE_KHR";
            case VK_OBJECT_TYPE_SWAPCHAIN_KHR: return "VK_OBJECT_TYPE_SWAPCHAIN_KHR";
            default: return "VK_OBJECT_TYPE_UNKNOWN";
        }
    }

    inline const std::string tecma_engine_status_messenger::recognize_vk_result(VkResult result) {
        switch (result) {
            case VK_SUCCESS: return "VK_SUCCESS";
            case VK_NOT_READY: return "VK_NOT_READY";
            case VK_TIMEOUT: return "VK_TIMEOUT";
            case VK_EVENT_SET: return "VK_EVENT_SET";
            case VK_EVENT_RESET: return "VK_EVENT_RESET";
            case VK_INCOMPLETE: return "VK_INCOMPLETE";
            case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
            case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
            case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
            case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
            case VK_ERROR_MEMORY_MAP_FAILED: return "VK_ERROR_MEMORY_MAP_FAILED";
            case VK_ERROR_LAYER_NOT_PRESENT: return "VK_ERROR_LAYER_NOT_PRESENT";
            case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
            case VK_ERROR_FEATURE_NOT_PRESENT: return "VK_ERROR_FEATURE_NOT_PRESENT";
            case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
            case VK_ERROR_TOO_MANY_OBJECTS: return "VK_ERROR_TOO_MANY_OBJECTS";
            case VK_ERROR_FORMAT_NOT_SUPPORTED: return "VK_ERROR_FORMAT_NOT_SUPPORTED";
            case VK_ERROR_FRAGMENTED_POOL: return "VK_ERROR_FRAGMENTED_POOL";
            case VK_ERROR_OUT_OF_POOL_MEMORY: return "VK_ERROR_OUT_OF_POOL_MEMORY";
            case VK_ERROR_INVALID_EXTERNAL_HANDLE: return "VK_ERROR_INVALID_EXTERNAL_HANDLE";
            case VK_ERROR_FRAGMENTATION: return "VK_ERROR_FRAGMENTATION";
            case VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS: return "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS";
            case VK_PIPELINE_COMPILE_REQUIRED: return "VK_PIPELINE_COMPILE_REQUIRED";
            #if defined(VK_API_VERSION_1_4)
                case VK_ERROR_NOT_PERMITTED: return "VK_ERROR_NOT_PERMITTED";
            #endif    
            case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
            case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR: return "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
            case VK_SUBOPTIMAL_KHR: return "VK_SUBOPTIMAL_KHR";
            case VK_ERROR_OUT_OF_DATE_KHR: return "VK_ERROR_OUT_OF_DATE_KHR";
            case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR: return "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR";
            case VK_ERROR_VALIDATION_FAILED_EXT: return "VK_ERROR_VALIDATION_FAILED_EXT";
            case VK_ERROR_INVALID_SHADER_NV: return "VK_ERROR_INVALID_SHADER_NV";
            case VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR: return "VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR";
            case VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT: return "VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT";
            case VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT: return "VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT";
            case VK_THREAD_IDLE_KHR: return "VK_THREAD_IDLE_KHR";
            case VK_THREAD_DONE_KHR: return "VK_THREAD_DONE_KHR";
            case VK_OPERATION_DEFERRED_KHR: return "VK_OPERATION_DEFERRED_KHR";
            case VK_OPERATION_NOT_DEFERRED_KHR: return "VK_OPERATION_NOT_DEFERRED_KHR";
            case VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR: return "VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR";
            case VK_ERROR_COMPRESSION_EXHAUSTED_EXT: return "VK_ERROR_COMPRESSION_EXHAUSTED_EXT"; 
            case VK_ERROR_INCOMPATIBLE_SHADER_BINARY_EXT: return "VK_ERROR_INCOMPATIBLE_SHADER_BINARY_EXT";
            default: return "VK_ERROR_UNKNOWN";

        }

    }

    inline const std::string tecma_engine_status_messenger::recognize_vk_function_mode(VkFunctionMode mode)    {
        switch(mode)    {
            case VK_FUNCTION_MODE_CREATE: return STATUS_MESSENGER_MESSAGES.CREATED;
            case VK_FUNCTION_MODE_ALLOCATE: return STATUS_MESSENGER_MESSAGES.ALLOCATED;
            case VK_FUNCTION_MODE_BIND: return STATUS_MESSENGER_MESSAGES.BINDED;
            case VK_FUNCTION_MODE_BEGIN: return STATUS_MESSENGER_MESSAGES.BEGUN;
            case VK_FUNCTION_MODE_END: return STATUS_MESSENGER_MESSAGES.ENDED;
            case VK_FUNCTION_MODE_MAP: return STATUS_MESSENGER_MESSAGES.MAPPED;
            case VK_FUNCTION_MODE_WAIT: return STATUS_MESSENGER_MESSAGES.WAITED;
            case VK_FUNCTION_MODE_RESET: return STATUS_MESSENGER_MESSAGES.RESETED;
            case VK_FUNCTION_MODE_SUBMIT: return STATUS_MESSENGER_MESSAGES.SUBMITED;
            case VK_FUNCTION_MODE_PRESENT: return STATUS_MESSENGER_MESSAGES.PRESENTED;
            default: return "UNKNOWN";

        }

    }

    const std::string tecma_engine_status_messenger::allign_vulkan_message(const std::string component)   {
        if(component == "VK_OBJECT_TYPE_QUEUE" || component == "VK_OBJECT_TYPE_BUFFER" || component == "VK_OBJECT_TYPE_PIPELINE" || component == "VK_OBJECT_TYPE_IMAGE_VIEW" || component == "VK_OBJECT_TYPE_SEMAPHORE" || component == "VK_OBJECT_TYPE_FENCE" || component == "VK_OBJECT_TYPE_IMAGE" || component == "VK_OBJECT_TYPE_DEVICE" || component == "VK_OBJECT_TYPE_INSTANCE" || component == "BEGUN" || component == "ENDED")
            return "\t\t\t";
        else if(component == "PRESENTED" || component == "VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT")
            return "\t";
        else
            return "\t\t";

    }

    const std::string tecma_engine_status_messenger::get_final_vk_status_message(const std::string vk_function_mode, const std::string vk_object_type, const std::string vk_result, void *vk_pointer)    { 
        std::string result = vk_function_mode + "[ " + vk_object_type + allign_vulkan_message(vk_object_type) + "] : [ " + vk_result + " ]"; 
        
        if(vk_function_mode == "CREATED" || vk_function_mode == "DESTOYED" || vk_result != "VK_SUCCESS") {
            std::stringstream vk_stream;
            vk_stream << vk_pointer;
            result += " : [ " + vk_stream.str() + "\t]\n";
        
        }
        else
            result += "\n";

        return result;
    
    }

    void tecma_engine_status_messenger::load_vulkan_dependencies(const VkDevice &_device)   {
        vkCmdPushDescriptorSetKHR = 
        (PFN_vkCmdPushDescriptorSetKHR)vkGetDeviceProcAddr(_device, "vkCmdPushDescriptorSetKHR");

        if(!vkCmdPushDescriptorSetKHR)
            throw std::runtime_error("nope");

    }

    // sekcja tecmy

    void tecma_engine_status_messenger::tecma_component_status(tecma_result result, tecma_object_type type) {
        const std::string status_message = get_final_tecma_status_message(recognize_tecma_object_type(type), recognize_tecma_result(result));

        std::cout << status_message;

    }

    inline const std::string tecma_engine_status_messenger::recognize_tecma_result(tecma_result result) {
        switch(result)  {
            case TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS: return "TECMA_CREATION_SUCCESS";
            case TECMA_ENGINE_COMPONENT_CREATED_WITH_FAILURE: return "TECMA_CREATION_FAILURE";
            case TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS: return "TECMA_DESTROY_SUCCESS";
            case TECMA_ENGINE_COMPONENT_DESTROY_WITH_FAILURE: return "TECMA_DESTROY_FAILURE";
            default: return "UNKNOWN_TECMA_RESULT";

        };

    }

    inline const std::string tecma_engine_status_messenger::recognize_tecma_object_type(tecma_object_type type) {
        switch(type)    {
            case TECMA_OBJECT_TYPE_DEVICE: return "TECMA_ENGINE_DEVICE";
            case TECMA_OBJECT_TYPE_SWAPCHAIN: return "TECMA_ENGINE_SWPACHAIN"; 
            case TECMA_OBJECT_TYPE_PIPELINE: return "TECMA_ENGINE_PIPELINE"; 
            case TECMA_OBJECT_TYPE_RENDERER: return "TECMA_ENGINE_RENDERER"; 
            case TECMA_OBJECT_TYPE_SHADERS: return "TECMA_ENGINE_SHADERS"; 
            case TECMA_OBJECT_TYPE_WINDOW: return "TECMA_ENGINE_WINDOW"; 
            case TECMA_OBJECT_TYPE_OBJECT: return "TECMA_ENGINE_OBJECT";
            case TECMA_OBJECT_TYPE_BUFFER: return "TECMA_ENGINE_BUFFER";
            case TECMA_OBJECT_TYPE_CAMERA: return "TECMA_ENGINE_CAMERA";
            case TECMA_OBJECT_TYPE_CORE: return "TECMA_ENGINE_CORE";
            default: return "TECMA_ENGINE_UNKNOWN";


        }

    }

    const std::string tecma_engine_status_messenger::get_final_tecma_status_message(const std::string _tecma_object_type, const std::string _tecma_result) { 
        std::string result = "\t[" + _tecma_object_type + " ] : [ " + _tecma_result + " ]\n"; 
        
        if(_tecma_object_type == "TECMA_OBJECT_TYPE_WINDOW")
            result = "\n" + result;

        return result;

    }
        
};