#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "geometry.h"
#include "render.h"
#include "sdl_utils.h"
#include "ui.h"

static bool ShouldQuit(const SDL_Event &e) {
    return e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE);
}

static void HandleMouseDown(const SDL_Event &e, SDL_Vertex *vertices, int &verticeApontada, bool &is_draggingvertice, bool &is_draggingpolygon) {
    float mouseX = e.button.x;
    float mouseY = e.button.y;

    verticeApontada = PointNearVertice(mouseX, mouseY, vertices, 4);

    if (verticeApontada >= 0) {
        is_draggingvertice = true;
    } else if (PointInVertexPolygon(mouseX, mouseY, vertices, 4)) {
        is_draggingpolygon = true;
    }
}

static void HandleMouseUp(bool &is_draggingvertice, bool &is_draggingpolygon, int &verticeApontada) {
    is_draggingvertice = false;
    is_draggingpolygon = false;
    verticeApontada = -1;
}

static void HandleMouseMotion(const SDL_Event &e, SDL_Vertex *vertices, int verticeApontada, bool is_draggingvertice, bool is_draggingpolygon) {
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

int main(int argc, char* argv[]) {

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* IMGtexture = nullptr;

    int width = 800;
    int height = 600;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erro", "Erro ao iniciar o subsistema", window);
        return 1;
    }

    if (!SDL_CreateWindowAndRenderer("Vicenzo PM", width, height, SDL_WINDOW_RESIZABLE, &window, &renderer)) { // use SDL_WINDOW_FULLSCREEN no lugar do 0
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erro", "Erro ao iniciar a janela ou renderer", window);
        SDL_Quit();
        return 1;
    }

    InitImGui(window, renderer);

    bool showHandles = true;
    float circleColor[3] = { 0.0f, 1.0f, 1.0f }; // Ciano

    IMGtexture = IMG_LoadTexture(renderer, "./data/dollar-16x16.png");
    SDL_SetTextureScaleMode(IMGtexture, SDL_SCALEMODE_NEAREST);

    SDL_Vertex vertices[4] = {
        { .position = { 100.0f, 100.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f }, .tex_coord = { 0.0f, 0.0f } }, // 0: TL
        { .position = { 300.0f, 100.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f }, .tex_coord = { 1.0f, 0.0f } }, // 1: TR
        { .position = { 300.0f, 300.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f }, .tex_coord = { 1.0f, 1.0f } }, // 2: BR
        { .position = { 100.0f, 300.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f }, .tex_coord = { 0.0f, 1.0f } }  // 3: BL
    };

    const int indices[6] = { 0, 1, 2, 0, 2, 3 };
    int verticeApontada = -1;

    bool running = true;
    bool is_draggingpolygon = false;
    bool is_draggingvertice = false;

    SDL_Event e;

    while (running) {

        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (ShouldQuit(e)) running = false;

            if (ImGui::GetIO().WantCaptureMouse) continue;

            if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT) {
                HandleMouseDown(e, vertices, verticeApontada, is_draggingvertice, is_draggingpolygon);
            }
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
                HandleMouseUp(is_draggingvertice, is_draggingpolygon, verticeApontada);
            }
            else if (e.type == SDL_EVENT_MOUSE_MOTION) {
                HandleMouseMotion(e, vertices, verticeApontada, is_draggingvertice, is_draggingpolygon);
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 120, 200, 255);
        BeginImGuiFrame();
        DrawSidebar(window, showHandles, circleColor, vertices);

        SDL_RenderClear(renderer);
        SDL_RenderGeometry(renderer, IMGtexture, vertices, 4, indices, 6);
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);

        if (showHandles) {
            DrawHandles(renderer, vertices, circleColor);
        }

        RenderImGui(renderer);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyTexture(IMGtexture);
    SDL_exit(window, renderer);

    return 0;
}