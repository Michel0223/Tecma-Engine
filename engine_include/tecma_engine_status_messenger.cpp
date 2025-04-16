#include "tecma_engine_status_messenger.hpp"

namespace tecma_engine {
    // sekcja vulkana

    namespace tecma_engine_status_messenger {
        PFN_vkCmdPushDescriptorSetKHR vkCmdPushDescriptorSetKHR = nullptr;
    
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
            default: return "UNKNOWN";

        }

    }

    const std::string tecma_engine_status_messenger::allign_vulkan_message(const std::string component)   {
        if(component == "VK_OBJECT_TYPE_BUFFER" || component == "VK_OBJECT_TYPE_PIPELINE" || component == "VK_OBJECT_TYPE_IMAGE_VIEW" || component == "VK_OBJECT_TYPE_SEMAPHORE" || component == "VK_OBJECT_TYPE_FENCE" || component == "VK_OBJECT_TYPE_IMAGE" || component == "VK_OBJECT_TYPE_DEVICE" || component == "VK_OBJECT_TYPE_INSTANCE" || component == "BEGUN" || component == "ENDED")
            return "\t\t\t";
        else if(component == "VK_OBJECT_TYPE_QUEUE" || component == "SUBMITED" || component == "PRESENTED" || component == "VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT")
            return "\t";
        else
            return "\t\t";

    }

    const std::string tecma_engine_status_messenger::get_final_vk_status_message(const std::string vk_function_mode, const std::string vk_object_type, const std::string vk_result, void *vk_pointer)    { 
        std::string result = "[ " + vk_function_mode + allign_vulkan_message(vk_function_mode) + "] : [ " + vk_object_type + allign_vulkan_message(vk_object_type) + "] : [ " + vk_result + " ]"; 
        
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