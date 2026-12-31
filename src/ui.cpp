#include "ui.h"
#include "file_dialog.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

void InitImGui(SDL_Window *window, SDL_Renderer *renderer) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void BeginImGuiFrame() {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void DrawSidebar(SDL_Window *window, bool &showHandles, float circleColor[3], SDL_Vertex *vertices) {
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
        OpenImageDialog(window);
    }
    ImGui::End();
}

void RenderImGui(SDL_Renderer *renderer) {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
}
