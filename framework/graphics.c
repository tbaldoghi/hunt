#include <SDL3/SDL_render.h>
// #include "app_base.h"

void draw_begin(SDL_Renderer *renderer) {
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);
}

void draw_texture() {
  
}

void draw_end(SDL_Renderer *renderer) {
  SDL_RenderPresent(renderer);
}