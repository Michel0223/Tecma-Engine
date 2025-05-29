#include "tecma_engine.hpp"

using namespace TecmaEngine;

#define TECMA_APP_MAJOR 1
#define TECMA_APP_MINOR 2
#define TECMA_APP_PATCH 2
#define TECMA_APP_NAME "Tecma App Demo"

int main()  {
    Tecma App(
        TECMA_APP_MAJOR,
        TECMA_APP_MINOR,
        TECMA_APP_PATCH,
        TECMA_APP_NAME
    );

    App.RunApplication();

}