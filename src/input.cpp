#include "input.h"

#include "geometry.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"

void Input_ProcessEvents(AppState& app) {
    SDL_Event e;

    while (SDL_PollEvent(&e)) {
        ImGui_ImplSDL3_ProcessEvent(&e);
        if (e.type == SDL_EVENT_QUIT) app.running = false;
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) app.running = false;

        if (ImGui::GetIO().WantCaptureMouse) continue;

        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
            app.mouseX = e.button.x;
            app.mouseY = e.button.y;

            app.verticeApontada = PointNearVertice(app.mouseX, app.mouseY, app.vertices, 4);

            if (app.verticeApontada >= 0) {
                app.is_draggingvertice = true;
            } else if (PointInVertexPolygon(app.mouseX, app.mouseY, app.vertices, 4)) {
                app.is_draggingpolygon = true;
            }
        }
        else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
            app.is_draggingvertice = false;
            app.is_draggingpolygon = false;
            app.verticeApontada = -1;
        }
        else if (e.type == SDL_EVENT_MOUSE_MOTION) {
            if (app.is_draggingvertice && app.verticeApontada >= 0) {
                app.vertices[app.verticeApontada].position.x = e.motion.x;
                app.vertices[app.verticeApontada].position.y = e.motion.y;
            } else if (app.is_draggingpolygon) {
                for (int i = 0; i < 4; i++) {
                    app.vertices[i].position.x += e.motion.xrel;
                    app.vertices[i].position.y += e.motion.yrel;
                }
            }
        }
    }
}
