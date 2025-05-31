#ifndef TECMA_ENGINE_ASSETS_MANAGER_HPP
#define TECMA_ENGINE_ASSETS_MANAGER_HPP

#include "tecma_engine_model.hpp"

namespace TecmaEngine   {
    class TecmaAssetsManager    {
        public:
            TecmaAssetsManager();

        private:
            void LoadModels(
                const std::string &ModelFilesDirectory

            );

            std::optional<std::vector<TecmaModel>> Models;

    };

};

#endif