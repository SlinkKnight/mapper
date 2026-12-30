#include "ui.h"

#include "file_dialog.h"
#include "geometry.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

void UI_Init(SDL_Window* window, SDL_Renderer* renderer) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void UI_Shutdown() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void UI_BeginFrame() {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void UI_DrawSidebar(AppState& app) {
    int winW = 0, winH = 0;
    SDL_GetWindowSize(app.window, &winW, &winH);
    const float sidebarW = 300.0f;

    ImGui::SetNextWindowPos(ImVec2(winW - sidebarW, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(sidebarW, (float)winH), ImGuiCond_Always);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("Configurações", nullptr, flags);
    ImGui::Checkbox("Mostrar alças", &app.showHandles);
    ImGui::ColorEdit3("Cor das alças", app.circleColor);

    if (ImGui::Button("Resetar pontos", ImVec2(-1, 0))) {
        ResetQuadVertices(app.vertices);
    }

    if (ImGui::Button("Nova imagem", ImVec2(-1, 0))) {
        FileDialog_OpenImage(app.window);
    }
    ImGui::End();
}

void UI_Render(SDL_Renderer* renderer) {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
}
