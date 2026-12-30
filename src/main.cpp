#include <SDL3/SDL_main.h>

#include "app.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    AppState app;

    if (!App_Init(app)) {
        return 1;
    }

    App_Run(app);
    App_Shutdown(app);

    return 0;
}