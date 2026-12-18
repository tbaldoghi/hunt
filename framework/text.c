#include <stdio.h>
#include "font.h"
#include "util.h"
#include "app_base.h"

#define BUFFER_SIZE 32

const SDL_Color COLOR = { 255, 255, 255, SDL_ALPHA_OPAQUE };

typedef struct {
  char *name;
  SDL_Texture *texture;
  SDL_FRect dst;
} Text;

Text texts[BUFFER_SIZE];

int next_text_index() {
  int counter = 0;

  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (texts[i].name == NULL) {

      return counter;
    }

    counter++;
  }
}

Text find_text(char *name) {
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (texts[i].name == NULL) {
      continue;
    }

    if (texts[i].name == name) {
      return texts[i];
    }
  }
}

Text create_text(char *name, char *string) {
  Text text;
  SDL_Surface *textSurface = NULL;
  textSurface = TTF_RenderText_Solid(font, string, 0, COLOR);

  if (textSurface) {
    text.texture = SDL_CreateTextureFromSurface(renderer, textSurface);

    SDL_DestroySurface(textSurface);
  }

  if (!text.texture) {
    error_message("Couldn't create text: %s\n");

    //return SDL_APP_FAILURE;
  }

  SDL_GetTextureSize(text.texture, &text.dst.w, &text.dst.h);

  text.name = name;

  return text;
}

SDL_AppResult add_text(char *name, char *string) {
  Text text = create_text(name, string);

  int index = next_text_index();
  texts[index] = text;

  return SDL_APP_CONTINUE;
}

SDL_AppResult update_text(char *name, char *string) {
  Text text = find_text(name);
  Text newText = create_text(name, string);

  Text *ptr = &text;
  Text *newPtr = &newText;

  ptr->name = newPtr->name;
  ptr->texture = newPtr->texture;
  ptr->dst = newPtr->dst;

  return SDL_APP_CONTINUE;
}

void text_close() {
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (texts[i].texture != NULL) {
      SDL_DestroyTexture(texts[i].texture);
    }
  }
}
