#include <SDL3_ttf/SDL_ttf.h>
#include "util.h"

#define SIZE 12

extern TTF_Font *font = NULL;

SDL_AppResult font_init() {
  if (!TTF_Init()) {
    error_message("Couldn't initialize SDL_ttf: %s\n");
  
    return SDL_APP_FAILURE;
  }

  font = TTF_OpenFont("calibri.ttf", SIZE);

  if (!font) {
    error_message("Couldn't load font: %s\n");

    return SDL_APP_FAILURE;
  }

  return SDL_APP_CONTINUE;
}

void font_close() {
  if (font) {
    TTF_CloseFont(font);
  }

  TTF_Quit();
}
