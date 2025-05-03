#include "tecma_window.hpp"

namespace __TECMA__ {
    __WINDOW__::__WINDOW__(
        int __Width__,
        int __Height__,
        const char* __Title__
    ) : __width__(__Width__), __height__(__Height__), __title__(__Title__)   {

        __create_window__();
        
    }

    __WINDOW__::~__WINDOW__()   {


    }

    GLFWwindow* __WINDOW__::__get_window__() { return __window__; }

    void __WINDOW__::__create_window__() {
        if(!glfwInit())
            __error_messenger__(__ERROR_FAILED_GLFW_INIT__);

        __window__ = glfwCreateWindow(__width__, __height__, __title__, nullptr, nullptr);

        if(!__window__)
            __error_messenger__(__ERROR_FAILED_CREATION_GLFW_WINDOW__);        

        glfwWindowHint(GLFW_NO_API, GLFW_CLIENT_API);

    }

}