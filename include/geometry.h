#pragma once

#include <SDL3/SDL.h>

int PointNearVertice(float px, float py, SDL_Vertex* vertices, int num_vertices);
bool PointInVertexPolygon(float px, float py, const SDL_Vertex* vertices, int num_vertices);
void ResetQuadVertices(SDL_Vertex* vertices);
