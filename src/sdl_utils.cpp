#include "sdl_utils.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

void SDL_exit(SDL_Window *window, SDL_Renderer *renderer) {

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_Quit();

}
