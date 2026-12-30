#include "file_dialog.h"

static const SDL_DialogFileFilter filters[] = {
    { "PNG images",  "png" },
    { "JPEG images", "jpg;jpeg" },
    { "All images",  "png;jpg;jpeg;bmp" }
};

static void SDLCALL callback(void* userdata, const char* const* filelist, int filter) {
    (void)userdata;
    (void)filter;

    if (!filelist) {
        SDL_Log("Erro no dialogo: %s", SDL_GetError());
        return;
    }
    if (!filelist[0]) {
        SDL_Log("Usuario cancelou");
        return;
    }

    SDL_Log("Arquivo escolhido: %s", filelist[0]);
}

void FileDialog_OpenImage(SDL_Window* window) {
    SDL_ShowOpenFileDialog(callback, nullptr, window, filters, 3, nullptr, true);
}
