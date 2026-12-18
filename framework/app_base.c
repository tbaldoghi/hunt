#include <SDL3/SDL_init.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "app_base.h"
#include "font.h"
#include "image.h"
#include "util.h"

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
bool is_initialized = false;
const float scale = 1.0f;

SDL_AppResult app_base_init(char *title, int window_width, int window_height, int viewport_width, int viewport_height) {
  if (!SDL_CreateWindowAndRenderer(title, window_width, window_height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    error_message("Couldn't create window and renderer:");

    return SDL_APP_FAILURE;
  }

  SDL_SetRenderLogicalPresentation(renderer, viewport_width, viewport_height, SDL_LOGICAL_PRESENTATION_LETTERBOX);
  SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_NEAREST);
  SDL_SetRenderScale(renderer, scale, scale);
  SDL_SetWindowFullscreen(window, false);

  font_init();

  is_initialized = true;

  return SDL_APP_CONTINUE;
}
