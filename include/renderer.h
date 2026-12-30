#pragma once

#include <cstdint>
#include <SDL3/SDL.h>
#include "app.h"

void DrawCircle(SDL_Renderer* renderer, int32_t centreX, int32_t centreY, int32_t radius);
void Renderer_RenderScene(const AppState& app);
