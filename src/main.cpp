#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "helpers.h"
#include <iostream>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

static const SDL_DialogFileFilter filters[] = {
    { "PNG images",  "png" },
    { "JPEG images", "jpg;jpeg" },
    { "All images",  "png;jpg;jpeg;bmp" }
};


static void SDLCALL callback(void* userdata, const char* const* filelist, int filter) {
    (void)userdata;
    (void)filter;

    if (!filelist) {
        SDL_Log("Erro no dialogo: %s", SDL_GetError());
        return;
    }
    if (!filelist[0]) {
        SDL_Log("Usuario cancelou");
        return;
    }

    SDL_Log("Arquivo escolhido: %s", filelist[0]);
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

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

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

    float mouseX, mouseY;


    while (running) {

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

        SDL_SetRenderDrawColor(renderer, 30, 120, 200, 255);
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        int winW = 0, winH = 0;
        SDL_GetWindowSize(window, &winW, &winH);
        const float sidebarW = 300.0f;

        ImGui::SetNextWindowPos(ImVec2(winW - sidebarW, 0.0f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(sidebarW, (float)winH), ImGuiCond_Always);

        ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse;

        ImGui::Begin("Configurações", nullptr, flags);
        ImGui::Checkbox("Mostrar alças", &showHandles);
        ImGui::ColorEdit3("Cor das alças", circleColor);

        if (ImGui::Button("Resetar pontos", ImVec2(-1, 0))) {
            vertices[0].position = { 100.0f, 100.0f };
            vertices[1].position = { 300.0f, 100.0f };
            vertices[2].position = { 300.0f, 300.0f };
            vertices[3].position = { 100.0f, 300.0f };
        }

        if (ImGui::Button("Nova imagem", ImVec2(-1, 0))) {
            SDL_ShowOpenFileDialog(callback, nullptr, window, filters, 3, nullptr, true);
        }
        ImGui::End();
        SDL_RenderClear(renderer);
        SDL_RenderGeometry(renderer, IMGtexture, vertices, 4, indices, 6);
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);

        if (showHandles) {
            SDL_SetRenderDrawColor(
                renderer,
                (Uint8)(circleColor[0] * 255),
                (Uint8)(circleColor[1] * 255),
                (Uint8)(circleColor[2] * 255),
                255
            );
            for (int i = 0; i < 4; i++)
            {
                DrawCircle(renderer, vertices[i].position.x, vertices[i].position.y, 10);
                if(i == 3) SDL_RenderLine(renderer, vertices[i].position.x, vertices[i].position.y, vertices[0].position.x, vertices[0].position.y);
                else SDL_RenderLine(renderer, vertices[i].position.x, vertices[i].position.y, vertices[i + 1].position.x, vertices[i + 1].position.y);

            }
        }

        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyTexture(IMGtexture);
    SDL_exit(window, renderer);

    return 0;
}