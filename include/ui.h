#pragma once

#include <SDL3/SDL.h>

void InitImGui(SDL_Window *window, SDL_Renderer *renderer);
void BeginImGuiFrame();
void DrawSidebar(SDL_Window *window, bool &showHandles, float circleColor[3], SDL_Vertex *vertices);
void RenderImGui(SDL_Renderer *renderer);
