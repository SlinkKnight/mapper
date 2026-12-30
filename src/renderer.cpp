#include "renderer.h"

void DrawCircle(SDL_Renderer* renderer, int32_t centreX, int32_t centreY, int32_t radius) {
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

void Renderer_RenderScene(const AppState& app) {
    SDL_SetRenderDrawColor(app.renderer, 30, 120, 200, 255);
    SDL_RenderClear(app.renderer);
    SDL_RenderGeometry(app.renderer, app.IMGtexture, app.vertices, 4, app.indices, 6);
    SDL_SetRenderDrawColor(app.renderer, 0, 255, 255, 255);

    if (app.showHandles) {
        SDL_SetRenderDrawColor(
            app.renderer,
            (Uint8)(app.circleColor[0] * 255),
            (Uint8)(app.circleColor[1] * 255),
            (Uint8)(app.circleColor[2] * 255),
            255
        );
        for (int i = 0; i < 4; i++)
        {
            DrawCircle(app.renderer, app.vertices[i].position.x, app.vertices[i].position.y, 10);
            if (i == 3) SDL_RenderLine(app.renderer, app.vertices[i].position.x, app.vertices[i].position.y, app.vertices[0].position.x, app.vertices[0].position.y);
            else SDL_RenderLine(app.renderer, app.vertices[i].position.x, app.vertices[i].position.y, app.vertices[i + 1].position.x, app.vertices[i + 1].position.y);
        }
    }
}
