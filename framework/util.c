#include <SDL3/SDL.h>

void error_message(char *message) {
  SDL_Log("%s: %s", message, SDL_GetError());
}
