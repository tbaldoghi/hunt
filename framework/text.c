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
Text newText;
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
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (texts[i].name == NULL) {
      continue;
    }

    if (strcmp(texts[i].name, name) == 0) {
      SDL_Surface *textSurface = NULL;
      textSurface = TTF_RenderText_Solid(font, string, 0, COLOR);
      Text *ptr = &texts[i];

      printf("%d\n", ptr->texture);
      SDL_DestroyTexture(ptr->texture); // This part works.
      ptr->texture = NULL;
      printf("%d\n", ptr->texture);

      if (textSurface) {
        ptr->texture = SDL_CreateTextureFromSurface(renderer, textSurface);
       // SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, textSurface);

        //memcpy(ptr->texture, texture, sizeof(texture));
        SDL_GetTextureSize(ptr->texture, &ptr->dst.w, &ptr->dst.h);
        SDL_DestroySurface(textSurface);
        //SDL_DestroyTexture(texture);
      }

      printf("%d\n", texts[i].texture);

      //texts[i].texture = newText.texture; // does nothing

      // printf("%f\n", ptr->dst.w);
      // printf("%f\n", newText.dst.w);
      /*printf("%d\n", ptr->texture);
      printf("%d\n", newText.texture);*/
      // ptr->texture = newText.texture; // not working
      //memcpy(ptr->texture, newText.texture, sizeof(newText.texture)); // not working
      //printf("%d\n", ptr->texture);
      //memcpy(ptr->dst, newText.dst, sizeof(newText.dst));

      return SDL_APP_CONTINUE;
    }
  }
  /*
  Text text = find_text(name);
  Text newText = create_text(name, string);

  printf("%d\n", text.texture);
  printf("%d\n", newText.texture);
  printf("%s\n", text.name);

  text.texture = newText.texture; // not working
  Text *ptr = &text;
  ptr->texture = newText.texture; // still not working

  printf("%d\n", text.texture);
  printf("%d\n", newText.texture);
*/
  return SDL_APP_CONTINUE;
}

void text_close() {
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (texts[i].texture != NULL) {
      SDL_DestroyTexture(texts[i].texture);
    }
  }
}
