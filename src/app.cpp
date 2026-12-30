#include "app.h"

#include <SDL3_image/SDL_image.h>

#include "input.h"
#include "renderer.h"
#include "ui.h"

void SDL_exit(SDL_Window* window, SDL_Renderer* renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    UI_Shutdown();
    SDL_Quit();
}

bool App_Init(AppState& app) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erro", "Erro ao iniciar o subsistema", app.window);
        return false;
    }

    if (!SDL_CreateWindowAndRenderer("Vicenzo PM", app.width, app.height, SDL_WINDOW_RESIZABLE, &app.window, &app.renderer)) { // use SDL_WINDOW_FULLSCREEN no lugar do 0
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erro", "Erro ao iniciar a janela ou renderer", app.window);
        SDL_Quit();
        return false;
    }

    UI_Init(app.window, app.renderer);

    app.IMGtexture = IMG_LoadTexture(app.renderer, "./data/dollar-16x16.png");
    SDL_SetTextureScaleMode(app.IMGtexture, SDL_SCALEMODE_NEAREST);

    return true;
}

void App_Run(AppState& app) {
    while (app.running) {
        Input_ProcessEvents(app);

        UI_BeginFrame();
        UI_DrawSidebar(app);

        Renderer_RenderScene(app);

        UI_Render(app.renderer);
        SDL_RenderPresent(app.renderer);
    }
}

void App_Shutdown(AppState& app) {
    SDL_DestroyTexture(app.IMGtexture);
    SDL_exit(app.window, app.renderer);
}
