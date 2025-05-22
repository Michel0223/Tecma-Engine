#ifndef TECMA_ENGINE_CAMERA_HPP
#define TECMA_ENGINE_CAMERA_HPP

#include "tecma_engine_core.hpp"

namespace TecmaEngine   {
    class TecmaCamera   {
        public:
            TecmaCamera();

        private:
            TecmaCameraSettings CameraSettings;
            TecmaCameraUniformBuffer CameraUniformBuffer;

    };

};

#endif