#pragma once

#include <cstdint>
#include <SDL3/SDL.h>

void DrawCircle(SDL_Renderer *renderer, int32_t centreX, int32_t centreY, int32_t radius);
void DrawHandles(SDL_Renderer *renderer, const SDL_Vertex *vertices, const float circleColor[3]);
