#pragma once

#include <SDL3/SDL.h>

struct AppState {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* IMGtexture = nullptr;

    int width = 800;
    int height = 600;

    bool showHandles = true;
    float circleColor[3] = { 0.0f, 1.0f, 1.0f }; // Ciano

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

    float mouseX = 0.0f;
    float mouseY = 0.0f;
};

bool App_Init(AppState& app);
void App_Run(AppState& app);
void App_Shutdown(AppState& app);
void SDL_exit(SDL_Window* window, SDL_Renderer* renderer);
