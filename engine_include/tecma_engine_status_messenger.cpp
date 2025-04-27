#include "tecma_engine_status_messenger.hpp"

/*

namespace __TECMA_ENGINE__ {
    // sekcja vulkana

    namespace tecma_engine_status_messenger {
        PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR = nullptr;


    }

    void tecma_engine_status_messenger::load_vulkan_dependencies(const VkDevice &_device)   {
        vkCmdPushDescriptorSetKHR = 
        (PFN_vkCmdPushDescriptorSetKHR)vkGetDeviceProcAddr(_device, "vkCmdPushDescriptorSetKHR");

        if(!vkCmdPushDescriptorSetKHR)
            throw std::runtime_error("nope");

    }

    void tecma_engine_status_messenger::vulkan_component_status(void *vk_pointer, VkResult result, VkObjectType type, VkFunctionMode mode)    {        
        if(result != VK_SUCCESS)    {
            const char* __MODE__ = recognize_vk_function_mode(mode);
            const char* __MODE_COLOR__ = get_vk_function_mode_color(mode);
            const char* __COMPONENT__ = recognize_component_type(type);
            const char* __VK_COLOR__ = "\033[38;2;156;3;100m\033[48;2;255;255;255m";
            const char* __COMPONENT_COLOR__ = "\033[38;2;0;155;57m";
            const char* __VK_RESULT__ = get_vk_result(result);
            const char* __VK_RESULT_COLOR__ = "\033[38;2;230;230;230m\033[48;2;0;0;0m";
            const char* __VK_POINTER_COLOR__ = "\033[38;2;119;32;0m\033[48;2;200;200;200m";

            printf("\033[38;2;0;255;223m[ %s%-11s\033[0m \033[38;2;0;255;223m] \033[38;2;34;42;121m: \033[38;2;0;255;223m[ \033[%sVK%s%-27s\033[1m\033[0m \033[38;2;0;255;223m] \033[38;2;34;42;121m: \033[38;2;0;255;223m[ %s%-53s\033[0m \033[38;2;0;255;223m] \033[38;2;34;42;121m: \033[38;2;0;255;223m[ \033[%s%-27p\033[1m\033[0m \033[38;2;0;255;223m]\033[0m\n", __MODE_COLOR__, __MODE__, __VK_COLOR__, __COMPONENT_COLOR__, __COMPONENT__, __VK_RESULT_COLOR__, __VK_RESULT__, __VK_POINTER_COLOR__, vk_pointer);
        }

    }

    inline const char* tecma_engine_status_messenger::recognize_component_type(VkObjectType type)  {
        switch(type)    {               
            case VK_OBJECT_TYPE_EVENT: return "Event";                 
            case VK_OBJECT_TYPE_FENCE: return "Fence";                 
            case VK_OBJECT_TYPE_IMAGE: return "Image";                                   
            case VK_OBJECT_TYPE_DEVICE: return "Device";                
            case VK_OBJECT_TYPE_BUFFER: return "Buffer";                
            case VK_OBJECT_TYPE_SAMPLER: return "Sampler";               
            case VK_OBJECT_TYPE_INSTANCE: return "Instance";              
            case VK_OBJECT_TYPE_PIPELINE: return "Pipeline";              
            case VK_OBJECT_TYPE_IMAGE_VIEW: return "ImageView";             
            case VK_OBJECT_TYPE_SEMAPHORE: return "Semaphore";             
            case VK_OBJECT_TYPE_QUERY_POOL: return "QueryPool";             
            case VK_OBJECT_TYPE_RENDER_PASS: return "RenderPass";            
            case VK_OBJECT_TYPE_BUFFER_VIEW: return "BufferView";            
            case VK_OBJECT_TYPE_SURFACE_KHR: return "SurfaceKHR";            
            case VK_OBJECT_TYPE_COMMAND_POOL: return "CommandPool";           
            case VK_OBJECT_TYPE_FRAMEBUFFER: return "Framebuffer";           
            case VK_OBJECT_TYPE_SWAPCHAIN_KHR: return "SwapchainKHR";          
            case VK_OBJECT_TYPE_SHADER_MODULE: return "ShaderModule";          
            case VK_OBJECT_TYPE_DEVICE_MEMORY: return "DeviceMemory";          
            case VK_OBJECT_TYPE_DESCRIPTOR_SET: return "DescriptorSet";         
            case VK_OBJECT_TYPE_COMMAND_BUFFER: return "CommandBuffer";         
            case VK_OBJECT_TYPE_PIPELINE_CACHE: return "PipelineCache";         
            case VK_OBJECT_TYPE_DESCRIPTOR_POOL: return "DescripotPool";         
            case VK_OBJECT_TYPE_PHYSICAL_DEVICE: return "PhysicalDevice";        
            case VK_OBJECT_TYPE_PIPELINE_LAYOUT: return "PipelineLayout";        
            case VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT: return "DescriptorSetLayout";   
            case VK_OBJECT_TYPE_QUEUE: return "Queue";
            default: return "UNKNOWN";
        
        }

    }

    inline const char* tecma_engine_status_messenger::get_vk_function_mode_color(VkFunctionMode mode)  {
        switch(mode)    {
            case VK_FUNCTION_MODE_CREATE: return "\033[38;2;0;255;0m";
            case VK_FUNCTION_MODE_ALLOCATE: return "\033[38;2;255;165;0m";
            case VK_FUNCTION_MODE_BIND: return "\033[38;2;0;0;255m";
            case VK_FUNCTION_MODE_BEGIN: return "\033[38;2;255;255;255m";
            case VK_FUNCTION_MODE_END: return "\033[38;2;154;154;154m";
            case VK_FUNCTION_MODE_MAP: return "\033[38;2;100;0;66m\033[48;2;200;200;200m";
            case VK_FUNCTION_MODE_WAIT: return "\033[38;2;206;0;137m";
            case VK_FUNCTION_MODE_RESET: return "\033[38;2;0;104;111m\033[48;2;200;200;200m";
            case VK_FUNCTION_MODE_SUBMIT: return "\033[38;2;125;0;0m\033[48;2;200;200;200m";
            case VK_FUNCTION_MODE_PRESENT: return "\033[38;2;129;203;0m";
            case VK_FUNCTION_MODE_CMD_BIND: return "\033[38;2;50;0;255m";
            case VK_FUNCTION_MODE_CMD_WAIT: return "\033[38;2;236;0;167m";
            case VK_FUNCTION_MODE_DESTROY: return "\033[38;2;255;0;0m";
            default: return "\033[0m";
            
        }

    }

    inline const char* tecma_engine_status_messenger::recognize_vk_function_mode(VkFunctionMode mode)    {
        switch(mode)    {
            case VK_FUNCTION_MODE_CREATE: return "CREATED";
            case VK_FUNCTION_MODE_ALLOCATE: return "ALLOCATED";
            case VK_FUNCTION_MODE_BIND: return "BINDED";
            case VK_FUNCTION_MODE_BEGIN: return "BEGUN";
            case VK_FUNCTION_MODE_END: return "ENDED";
            case VK_FUNCTION_MODE_MAP: return "MAPPED";
            case VK_FUNCTION_MODE_WAIT: return "WAITED";
            case VK_FUNCTION_MODE_RESET: return "RESETED";
            case VK_FUNCTION_MODE_SUBMIT: return "SUBMITED";
            case VK_FUNCTION_MODE_PRESENT: return "PRESENTED";
            case VK_FUNCTION_MODE_CMD_BIND: return "CMD_BINDED";
            case VK_FUNCTION_MODE_CMD_WAIT: return "CMD_WAITED";
            case VK_FUNCTION_MODE_DESTROY: return "DESTROYED";
            default: return "UNKNOWN";

        }

    }

    inline const char* tecma_engine_status_messenger::get_vk_result(VkResult result)   {
        switch(result)  { 
            case VK_SUCCESS: return                                             "VK_SUCCESS";
            case VK_NOT_READY: return                                           "VK_NOT_READY";
            case VK_TIMEOUT: return                                             "VK_TIMEOUT";
            case VK_EVENT_SET: return                                           "VK_EVENT_SET";
            case VK_EVENT_RESET: return                                         "VK_EVENT_RESET";
            case VK_INCOMPLETE: return                                          "VK_INCOMPLETE";
            case VK_ERROR_OUT_OF_HOST_MEMORY: return                            "VK_ERROR_OUT_OF_HOST_MEMORY";
            case VK_ERROR_OUT_OF_DEVICE_MEMORY: return                          "VK_ERROR_OUT_OF_DEVICE_MEMORY";
            case VK_ERROR_INITIALIZATION_FAILED: return                         "VK_ERROR_INITIALIZATION_FAILED";
            case VK_ERROR_DEVICE_LOST: return                                   "VK_ERROR_DEVICE_LOST";
            case VK_ERROR_MEMORY_MAP_FAILED: return                             "VK_ERROR_MEMORY_MAP_FAILED";
            case VK_ERROR_LAYER_NOT_PRESENT: return                             "VK_ERROR_LAYER_NOT_PRESENT";
            case VK_ERROR_EXTENSION_NOT_PRESENT: return                         "VK_ERROR_EXTENSION_NOT_PRESENT";
            case VK_ERROR_FEATURE_NOT_PRESENT: return                           "VK_ERROR_FEATURE_NOT_PRESENT";
            case VK_ERROR_INCOMPATIBLE_DRIVER: return                           "VK_ERROR_INCOMPATIBLE_DRIVER";
            case VK_ERROR_TOO_MANY_OBJECTS: return                              "VK_ERROR_TOO_MANY_OBJECTS";
            case VK_ERROR_FORMAT_NOT_SUPPORTED: return                          "VK_ERROR_FORMAT_NOT_SUPPORTED";
            case VK_ERROR_FRAGMENTED_POOL: return                               "VK_ERROR_FRAGMENTED_POOL";
            case VK_ERROR_UNKNOWN: return                                       "VK_ERROR_UNKNOWN";
            case VK_ERROR_OUT_OF_POOL_MEMORY: return                            "VK_ERROR_OUT_OF_POOL_MEMORY";
            case VK_ERROR_INVALID_EXTERNAL_HANDLE: return                       "VK_ERROR_INVALID_EXTERNAL_HANDLE";
            case VK_ERROR_FRAGMENTATION: return                                 "VK_ERROR_FRAGMENTATION";
            case VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS: return                "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS";
            case VK_PIPELINE_COMPILE_REQUIRED: return                           "VK_PIPELINE_COMPILE_REQUIRED";
            case VK_ERROR_NOT_PERMITTED: return                                 "VK_ERROR_NOT_PERMITTED";
            case VK_ERROR_SURFACE_LOST_KHR: return                              "VK_ERROR_SURFACE_LOST_KHR";
            case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR: return                      "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
            case VK_SUBOPTIMAL_KHR: return                                      "VK_SUBOPTIMAL_KHR";
            case VK_ERROR_OUT_OF_DATE_KHR: return                               "VK_ERROR_OUT_OF_DATE_KHR";
            case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR: return                      "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR";
            case VK_ERROR_VALIDATION_FAILED_EXT: return                         "VK_ERROR_VALIDATION_FAILED_EXT";
            case VK_ERROR_INVALID_SHADER_NV: return                             "VK_ERROR_INVALID_SHADER_NV";
            case VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR: return                 "VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR: return        "VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR: return     "VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR: return        "VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR: return         "VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR: return           "VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR";
            case VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT: return  "VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT"; // najdluzsze
            case VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT: return           "VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT";
            case VK_THREAD_IDLE_KHR: return                                     "VK_THREAD_IDLE_KHR";
            case VK_THREAD_DONE_KHR: return                                     "VK_THREAD_DONE_KHR";
            case VK_OPERATION_DEFERRED_KHR: return                              "VK_OPERATION_DEFERRED_KHR";
            case VK_OPERATION_NOT_DEFERRED_KHR: return                          "VK_OPERATION_NOT_DEFERRED_KHR";
            case VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR: return              "VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR";
            case VK_ERROR_COMPRESSION_EXHAUSTED_EXT: return                     "VK_ERROR_COMPRESSION_EXHAUSTED_EXT";
            case VK_INCOMPATIBLE_SHADER_BINARY_EXT: return                      "VK_INCOMPATIBLE_SHADER_BINARY_EXT";
            case VK_PIPELINE_BINARY_MISSING_KHR: return                         "VK_PIPELINE_BINARY_MISSING_KHR";
            case VK_ERROR_NOT_ENOUGH_SPACE_KHR: return                          "VK_ERROR_NOT_ENOUGH_SPACE_KHR";
            default: return                                                     "VK_ERROR_UNKNOW";

        }

    }

    // sekcja tecmy

    void tecma_engine_status_messenger::tecma_component_status(tecma_result result, tecma_object_type type) {
        const std::string status_message = get_final_tecma_status_message(recognize_tecma_object_type(type), recognize_tecma_result(result));

        std::cout << "\n" << status_message;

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
            case TECMA_OBJECT_TYPE_DEVICE: return    "TECMA_ENGINE_DEVICE";
            case TECMA_OBJECT_TYPE_SWAPCHAIN: return "TECMA_ENGINE_SWPACHAIN"; 
            case TECMA_OBJECT_TYPE_PIPELINE: return  "TECMA_ENGINE_PIPELINE"; 
            case TECMA_OBJECT_TYPE_RENDERER: return  "TECMA_ENGINE_RENDERER"; 
            case TECMA_OBJECT_TYPE_SHADERS: return   "TECMA_ENGINE_SHADERS"; 
            case TECMA_OBJECT_TYPE_WINDOW: return    "TECMA_ENGINE_WINDOW"; 
            case TECMA_OBJECT_TYPE_OBJECT: return    "TECMA_ENGINE_OBJECT";
            case TECMA_OBJECT_TYPE_BUFFER: return    "TECMA_ENGINE_BUFFER";
            case TECMA_OBJECT_TYPE_CAMERA: return    "TECMA_ENGINE_CAMERA";
            case TECMA_OBJECT_TYPE_CORE: return      "TECMA_ENGINE_CORE";
            default: return                          "TECMA_ENGINE_UNKNOWN";


        }

    }

    const std::string tecma_engine_status_messenger::get_final_tecma_status_message(const std::string _tecma_object_type, const std::string _tecma_result) { 
        std::string result = "\t[" + _tecma_object_type + " ] : [ " + _tecma_result + " ]\n"; 
        
        if(_tecma_object_type == "TECMA_OBJECT_TYPE_WINDOW")
            result = "\n" + result;

        return result;

    }
        
};*/