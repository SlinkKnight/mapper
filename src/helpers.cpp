#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cstdio>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#define DEADZONE 10

void SDL_exit(SDL_Window *window, SDL_Renderer *renderer) {

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_Quit();

}

bool PointInVertexPolygon(float px, float py, const SDL_Vertex *vertices, int num_vertices) {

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

int PointNearVertice(float px, float py, SDL_Vertex *vertices, int num_vertices) {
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

void DrawCircle(SDL_Renderer * renderer, int32_t centreX, int32_t centreY, int32_t radius){
   const int32_t diameter = (radius * 2);

   int32_t x = (radius - 1);
   int32_t y = 0;
   int32_t tx = 1;
   int32_t ty = 1;
   int32_t error = (tx - diameter);

   while (x >= y)
   {
      //  Each of the following renders an octant of the circle
      SDL_RenderPoint(renderer, centreX + x, centreY - y);
      SDL_RenderPoint(renderer, centreX + x, centreY + y);
      SDL_RenderPoint(renderer, centreX - x, centreY - y);
      SDL_RenderPoint(renderer, centreX + y, centreY - x);
      SDL_RenderPoint(renderer, centreX + y, centreY + x);
      SDL_RenderPoint(renderer, centreX - y, centreY - x);
      SDL_RenderPoint(renderer, centreX - y, centreY + x);
      SDL_RenderPoint(renderer, centreX - x, centreY + y);

      if (error <= 0)
      {
         ++y;
         error += ty;
         ty += 2;
      }

      if (error > 0)
      {
         --x;
         tx += 2;
         error += (tx - diameter);
      }
   }
}