#include "tecma_engine_renderer.hpp"

namespace __TECMA_ENGINE__  {
    __TECMA_ENGINE_RENDERER__::__TECMA_ENGINE_RENDERER__() {


    }

    __TECMA_VK_RENDERER_CREATION_COMPONENTS__ &__TECMA_ENGINE_RENDERER__::__get_renderer_components__()  { return __renderer_components__; }

};

/*

namespace __TECMA_ENGINE__   {
    tecma_engine_renderer::tecma_engine_renderer(std::unique_ptr<tecma_engine_window> &_window, std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, const std::string &vert_path, const std::string &frag_path)    {
        _pipeline = std::make_unique<tecma_engine_pipeline>(_device, _swapchain, vert_path, frag_path);
        _object = std::make_unique<tecma_engine_object>(_device);

        float aspect_ratio = _device->get_capabilities().currentExtent.width / _device->get_capabilities().currentExtent.height; 

        _camera = std::make_unique<tecma_engine_camera>(_pipeline, _device, glm::vec3{0.0f, 0.0f, 0.0f}, glm::vec3{0.0f, 0.0f, 0.0f}, glm::radians(90.0f), 0.001f, 1000.0f, aspect_ratio);

        create_command_buffers(_device, _swapchain);

        // glfwSetWindowUserPointer(_window->get_window(), &_camera);

        controler = std::make_unique<tecma_engine_program_controler>(_window, _camera);

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_CREATED_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_RENDERER);

    }

    void tecma_engine_renderer::clean_renderer_class(std::unique_ptr<tecma_engine_device> &_device)    {
        vkDeviceWaitIdle(_device->get_device());
        
        for(int i = 0; i < _commandbuffers.size(); i++)
            vkFreeCommandBuffers(_device->get_device(), _device->get_command_pool(), 1, &_commandbuffers[i]);
        _pipeline->clean_pipeline_class(_device);
        _object->clear_object_class(_device);
        _camera->clean_camera_class();

        _pipeline.reset();
        _object.reset();

        tecma_engine_status_messenger::tecma_component_status(tecma_engine_status_messenger::TECMA_ENGINE_COMPONENT_DESTROY_WITH_SUCCESS, tecma_engine_status_messenger::TECMA_OBJECT_TYPE_RENDERER);

    }

    void tecma_engine_renderer::main_loop(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, std::unique_ptr<tecma_engine_window> &_window)   {        
        while(application_running)  {            
            glfwPollEvents();

            if(glfwGetKey(_window->get_window(), GLFW_KEY_ESCAPE) == GLFW_PRESS || glfwWindowShouldClose(_window->get_window()))
                application_running = false;
           
            draw_frame(_device, _swapchain, _window);

        }

    }

    void tecma_engine_renderer::refresh_window(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain)  {
        _swapchain->recreate_swapchain(_device);
        for(int i = 0; i < _commandbuffers.size(); i++)
            vkFreeCommandBuffers(_device->get_device(), _device->get_command_pool(), 1, &_commandbuffers[i]);
        create_command_buffers(_device, _swapchain);

    }

    void tecma_engine_renderer::draw_frame(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, std::unique_ptr<tecma_engine_window> &_window) {
        window_is_gone = _device->window_gone();        
        _device->update_capabilities();

        if(_window->was_resized(_device->get_capabilities().currentExtent.width, _device->get_capabilities().currentExtent.height) && !window_is_gone) {
            refresh_window(_device, _swapchain);
            return;

        }

        if(!window_is_gone)   {
       
            auto result = _swapchain->acquire_next_swapchain_image(_device, &frame_index);
            
            if(result == VK_ERROR_OUT_OF_DATE_KHR)  {
                refresh_window(_device, _swapchain);
                return;

            }
            else if(result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
                throw std::runtime_error("acquire_next_image() zakonczone niepowodzeniem");

            record_command_buffer(_device, _swapchain, frame_index);
            result = _swapchain->submit_command_buffers(_device, &_commandbuffers[frame_index], &frame_index);

            if(result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
                refresh_window(_device, _swapchain);

        }
    
    }

    void tecma_engine_renderer::record_command_buffer(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain, int image_index)  {
        VkCommandBufferBeginInfo _commandbuffer_begin_info{};
        VkRenderPassBeginInfo _renderpass_begin_info{};
        VkViewport _viewport;
        VkRect2D _scissors;
        VkClearValue _clear_value[2];

        _commandbuffer_begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        _commandbuffer_begin_info.pNext = nullptr;
        _commandbuffer_begin_info.flags = 0;  
        _commandbuffer_begin_info.pInheritanceInfo = nullptr;

        tecma_engine_status_messenger::vulkan_component_status(_commandbuffers[image_index], vkBeginCommandBuffer(_commandbuffers[image_index], &_commandbuffer_begin_info), VK_OBJECT_TYPE_COMMAND_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_BEGIN);

        _clear_value[0].color = {1.f, 1.f, 1.f, 1.f};
        _clear_value[1].depthStencil = {1.0f, 0};

        _renderpass_begin_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        _renderpass_begin_info.pNext = nullptr;
        _renderpass_begin_info.renderPass = _swapchain->get_renderpass(); 
        _renderpass_begin_info.renderArea.offset = {0, 0};
        _renderpass_begin_info.renderArea.extent = _device->get_capabilities().currentExtent; 
        _renderpass_begin_info.pClearValues = _clear_value;    
        _renderpass_begin_info.clearValueCount = 2;
        _renderpass_begin_info.framebuffer = _swapchain->get_framebuffer(image_index); 

        _scissors.extent = _device->get_capabilities().currentExtent;
        _scissors.offset = {0, 0};

        _viewport.width = static_cast<float>(_device->get_capabilities().currentExtent.width);
        _viewport.height = static_cast<float>(_device->get_capabilities().currentExtent.height);
        _viewport.x = 0;
        _viewport.y = 0;
        _viewport.minDepth = 0.0f;
        _viewport.maxDepth = 1.0f;

        vkCmdBeginRenderPass(_commandbuffers[image_index], &_renderpass_begin_info, VK_SUBPASS_CONTENTS_INLINE);
            vkCmdSetViewport(_commandbuffers[image_index], 0, 1, &_viewport);
            vkCmdSetScissor(_commandbuffers[image_index], 0, 1, &_scissors);
            _pipeline->bind_pipeline(_commandbuffers[image_index]);
            _pipeline->push_descriptor_set(_device, _camera->get_camera_buffer().get_buffer(), _commandbuffers[image_index]);
            _object->bind_vertex_buffer(_device, _commandbuffers[image_index]);
            _object->bind_index_buffer(_device, _commandbuffers[image_index]);
            _object->draw_vertices(_device, _commandbuffers[image_index]);    
        vkCmdEndRenderPass(_commandbuffers[image_index]);

        tecma_engine_status_messenger::vulkan_component_status(_commandbuffers[image_index], vkEndCommandBuffer(_commandbuffers[image_index]), VK_OBJECT_TYPE_COMMAND_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_END);

    }

    void tecma_engine_renderer::create_command_buffers(std::unique_ptr<tecma_engine_device> &_device, std::unique_ptr<tecma_engine_swapchain> &_swapchain)   {
        VkCommandBufferAllocateInfo alloc_info{};
        _commandbuffers.resize(tecma_engine_swapchain::MAX_FRAME_IN_FLIGHT);

        alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        alloc_info.pNext = nullptr;
        alloc_info.commandBufferCount = static_cast<uint32_t>(_commandbuffers.size());
        alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc_info.commandPool = _device->get_command_pool();

        for(auto &_commandbuffer : _commandbuffers)
            vkAllocateCommandBuffers(_device->get_device(), &alloc_info, &_commandbuffer), VK_OBJECT_TYPE_COMMAND_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_ALLOCATE);
               
        for(uint32_t i = 0; i < _commandbuffers.size(); i++) {
            VkCommandBufferBeginInfo _commandbuffer_begin_info{};
            VkRenderPassBeginInfo _renderpass_begin_info{};
            VkViewport _viewport;
            VkRect2D _scissors;
            VkClearValue _clear_value[2];

            _commandbuffer_begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            _commandbuffer_begin_info.pNext = nullptr;
            _commandbuffer_begin_info.flags = 0;  
            _commandbuffer_begin_info.pInheritanceInfo = nullptr;

            tecma_engine_status_messenger::vulkan_component_status(_commandbuffers[i], vkBeginCommandBuffer(_commandbuffers[i], &_commandbuffer_begin_info), VK_OBJECT_TYPE_COMMAND_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_BEGIN);
     
            _clear_value[0].color = {1.f, 1.f, 1.f, 1.f};
            _clear_value[1].depthStencil = {1.0f, 0};

            _renderpass_begin_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
            _renderpass_begin_info.pNext = nullptr;
            _renderpass_begin_info.renderPass = _swapchain->get_renderpass(); 
            _renderpass_begin_info.renderArea.offset = {0, 0};
            _renderpass_begin_info.renderArea.extent = _device->get_capabilities().currentExtent; 
            _renderpass_begin_info.pClearValues = _clear_value;    
            _renderpass_begin_info.clearValueCount = 2;
            _renderpass_begin_info.framebuffer = _swapchain->get_framebuffer(i); 

            _scissors.extent = _device->get_capabilities().currentExtent;
            _scissors.offset = {0, 0};

            _viewport.width = static_cast<float>(_device->get_capabilities().currentExtent.width);
            _viewport.height = static_cast<float>(_device->get_capabilities().currentExtent.height);
            _viewport.x = 0;
            _viewport.y = 0; // (_device->get_capabilities().currentExtent.height - _viewport.height) / 2.0f;
            _viewport.minDepth = 0.0f;
            _viewport.maxDepth = 1.0f;

            vkCmdBeginRenderPass(_commandbuffers[i], &_renderpass_begin_info, VK_SUBPASS_CONTENTS_INLINE);
                vkCmdSetViewport(_commandbuffers[i], 0, 1, &_viewport);
                vkCmdSetScissor(_commandbuffers[i], 0, 1, &_scissors);
                _pipeline->bind_pipeline(_commandbuffers[i]);
                _pipeline->push_descriptor_set(_device, _camera->get_camera_buffer().get_buffer(), _commandbuffers[i]);
                _object->bind_vertex_buffer(_device, _commandbuffers[i]);
                _object->bind_index_buffer(_device, _commandbuffers[i]);
                _object->draw_vertices(_device, _commandbuffers[i]);    
            vkCmdEndRenderPass(_commandbuffers[i]);

            tecma_engine_status_messenger::vulkan_component_status(_commandbuffers[i], vkEndCommandBuffer(_commandbuffers[i]), VK_OBJECT_TYPE_COMMAND_BUFFER, tecma_engine_status_messenger::VK_FUNCTION_MODE_END);

        }

    }

};*/