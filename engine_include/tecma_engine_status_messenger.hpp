#ifndef TECMA_ENGINE_STATUS_MESSENGER_HPP
#define TECMA_ENGINE_STATUS_MESSENGER_HPP

/*

namespace __TECMA_ENGINE__  {
    namespace tecma_engine_status_messenger {
        extern PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR;
        
        typedef enum tecma_result   {
            TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS = 0,
            TECMA_ENGINE_COMPONENT_CREATED_WITH_FAILURE = -1,
            TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS = 1,
            TECMA_ENGINE_COMPONENT_DESTROY_WITH_FAILURE = -2,

        } tecma_result;

        typedef enum tecma_object_type  {
            TECMA_OBJECT_TYPE_DEVICE = 0,
            TECMA_OBJECT_TYPE_SWAPCHAIN = 1,
            TECMA_OBJECT_TYPE_PIPELINE = 2,
            TECMA_OBJECT_TYPE_RENDERER = 3,
            TECMA_OBJECT_TYPE_SHADERS = 4,
            TECMA_OBJECT_TYPE_WINDOW = 5,
            TECMA_OBJECT_TYPE_OBJECT = 6,
            TECMA_OBJECT_TYPE_BUFFER = 7,
            TECMA_OBJECT_TYPE_CAMERA = 8,
            TECMA_OBJECT_TYPE_CORE = 9,

        } tecma_object_type;

        // sekcja vulkana

        typedef enum VkFunctionMode   {
            VK_FUNCTION_MODE_CREATE = 0,
            VK_FUNCTION_MODE_ALLOCATE = 1,
            VK_FUNCTION_MODE_BIND = 2,
            VK_FUNCTION_MODE_BEGIN = 3,
            VK_FUNCTION_MODE_END = 4,
            VK_FUNCTION_MODE_MAP = 5,
            VK_FUNCTION_MODE_WAIT = 6,
            VK_FUNCTION_MODE_RESET = 7,
            VK_FUNCTION_MODE_SUBMIT = 8,
            VK_FUNCTION_MODE_PRESENT = 9,
            VK_FUNCTION_MODE_CMD_BIND = 10,
            VK_FUNCTION_MODE_CMD_WAIT = 11,
            VK_FUNCTION_MODE_DESTROY = 12,

        } VkFunctionMode;

        void vulkan_component_status(void *vk_pointer, VkResult result, VkObjectType type, VkFunctionMode mode);
        void load_vulkan_dependencies(const VkDevice &_device);
        inline const char* recognize_component_type(VkObjectType type);
        inline const char* get_vk_function_mode_color(VkFunctionMode mode);
        inline const char* recognize_vk_function_mode(VkFunctionMode mode);
        inline const char* get_vk_result(VkResult result);

        // sekcja tecmy

        void tecma_component_status(tecma_result result, tecma_object_type type);
        inline const std::string recognize_tecma_result(tecma_result result);
        inline const std::string recognize_tecma_object_type(tecma_object_type type);
        const std::string get_final_tecma_status_message(const std::string _tecma_object_type, const std::string _tecma_result);

    };

};*/

#endif