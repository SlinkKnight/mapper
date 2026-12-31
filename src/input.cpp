#include "input.h"
#include "geometry.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"

void PollInputs(
    SDL_Event &e,
    bool &running,
    bool &is_draggingvertice,
    bool &is_draggingpolygon,
    int &verticeApontada,
    SDL_Vertex *vertices,
    float &mouseX,
    float &mouseY
) {
    while (SDL_PollEvent(&e)) {
        ImGui_ImplSDL3_ProcessEvent(&e);
        if (e.type == SDL_EVENT_QUIT) running = false;
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) running = false;

        if (ImGui::GetIO().WantCaptureMouse) continue;

        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
            mouseX = e.button.x;
            mouseY = e.button.y;

            verticeApontada = PointNearVertice(mouseX, mouseY, vertices, 4);

            if (verticeApontada >= 0) {
                is_draggingvertice = true;
            } else if (PointInVertexPolygon(mouseX, mouseY, vertices, 4)) {
                is_draggingpolygon = true;
            }
        }
        else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
            is_draggingvertice = false;
            is_draggingpolygon = false;
            verticeApontada = -1;
        }
        else if (e.type == SDL_EVENT_MOUSE_MOTION) {
            if (is_draggingvertice && verticeApontada >= 0) {
                vertices[verticeApontada].position.x = e.motion.x;
                vertices[verticeApontada].position.y = e.motion.y;
            } else if (is_draggingpolygon) {
                for (int i = 0; i < 4; i++) {
                    vertices[i].position.x += e.motion.xrel;
                    vertices[i].position.y += e.motion.yrel;
                }
            }
        }
    }
}
