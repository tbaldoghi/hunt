#include <SDL3/SDL.h>

void error_message(char *message) {
  SDL_Log("%s: %s", message, SDL_GetError());
}

char *strcopy_safe(char *string) {
  return SDL_strndup(string, sizeof(string));
}
