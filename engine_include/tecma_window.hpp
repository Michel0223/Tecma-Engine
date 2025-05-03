#ifndef TECMA_WINDOW_HPP
#define TECMA_WINDOW_HPP

#include "tecma_core.hpp"

namespace __TECMA__ {
    class __WINDOW__  {
        public:
            __WINDOW__(
                int __Width__,
                int __Height__,
                const char* __Title__
            );
            ~__WINDOW__();

            GLFWwindow* __get_window__();

        private:
            int __width__;
            int __height__;
            const char* __title__;
            GLFWwindow* __window__;
            
            void __create_window__();

    };

};

#endif
