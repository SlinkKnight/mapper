#pragma once

#include <SDL3/SDL.h>
#include "app.h"

void UI_Init(SDL_Window* window, SDL_Renderer* renderer);
void UI_Shutdown();
void UI_BeginFrame();
void UI_DrawSidebar(AppState& app);
void UI_Render(SDL_Renderer* renderer);
