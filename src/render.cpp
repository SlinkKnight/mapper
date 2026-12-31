#include "render.h"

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

void DrawHandles(SDL_Renderer *renderer, const SDL_Vertex *vertices, const float circleColor[3]) {
    SDL_SetRenderDrawColor(
        renderer,
        (Uint8)(circleColor[0] * 255),
        (Uint8)(circleColor[1] * 255),
        (Uint8)(circleColor[2] * 255),
        255
    );
    for (int i = 0; i < 4; i++)
    {
        DrawCircle(renderer, vertices[i].position.x, vertices[i].position.y, 10);
        if(i == 3) SDL_RenderLine(renderer, vertices[i].position.x, vertices[i].position.y, vertices[0].position.x, vertices[0].position.y);
        else SDL_RenderLine(renderer, vertices[i].position.x, vertices[i].position.y, vertices[i + 1].position.x, vertices[i + 1].position.y);

    }
}
