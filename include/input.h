#pragma once

#include <SDL3/SDL.h>

void PollInputs(
    SDL_Event &e,
    bool &running,
    bool &is_draggingvertice,
    bool &is_draggingpolygon,
    int &verticeApontada,
    SDL_Vertex *vertices,
    float &mouseX,
    float &mouseY
);
