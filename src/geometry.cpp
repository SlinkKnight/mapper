#include "geometry.h"

#include <cstdio>

#define DEADZONE 10

bool PointInVertexPolygon(float px, float py, const SDL_Vertex* vertices, int num_vertices) {
    bool inside = false;

    for (int i = 0, j = num_vertices - 1; i < num_vertices; j = i++) {
        float xi = vertices[i].position.x;
        float yi = vertices[i].position.y;
        float xj = vertices[j].position.x;
        float yj = vertices[j].position.y;

        bool intersect = ((yi > py) != (yj > py)) && (px < (xj - xi) * (py - yi) / (yj - yi) + xi);
        if (intersect) {
            inside = !inside;
        }
    }

    return inside;
}

int PointNearVertice(float px, float py, SDL_Vertex* vertices, int num_vertices) {
    for (int i = 0; i < num_vertices; i++) {
        if (px - DEADZONE < vertices[i].position.x && px + DEADZONE > vertices[i].position.x) {
            printf("ta no x");
            if (py - DEADZONE < vertices[i].position.y && py + DEADZONE > vertices[i].position.y) {
                printf("ta perto");
                return i;
            }
        }
    }
    return -1;
}

void ResetQuadVertices(SDL_Vertex* vertices) {
    vertices[0].position = { 100.0f, 100.0f };
    vertices[1].position = { 300.0f, 100.0f };
    vertices[2].position = { 300.0f, 300.0f };
    vertices[3].position = { 100.0f, 300.0f };
}
