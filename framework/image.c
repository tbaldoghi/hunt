#include <stdio.h>
#include <SDL3_image/SDL_image.h>
#include "util.h"
#include "app_base.h"

#define BUFFER_SIZE 96

typedef struct {
  char *name;
  SDL_FRect dst;
  SDL_Texture *texture;
} Image;

Image images[BUFFER_SIZE];

SDL_AppResult load_texture(Image *image, char *file_name) {
  SDL_Surface *image_surface = SDL_LoadPNG(file_name);

  if (!image_surface) {
    error_message("Couldn't load png: %s\n");
  
    return SDL_APP_FAILURE;
  }

  image->texture = SDL_CreateTextureFromSurface(renderer, image_surface);

  if (!image->texture) {
    error_message("Couldn't load texture: %s\n");

    return SDL_APP_FAILURE;
  }

  SDL_DestroySurface(image_surface);
  image_surface = NULL;

  return SDL_APP_CONTINUE;
}

int next_index() {
  int counter = 0;

  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (images[i].name == NULL) {

      return counter;
    }

    counter++;
  }
}

SDL_AppResult add_image(char *name, char *fileName) {
  Image image;
  SDL_AppResult result = load_texture(&image, fileName);

  if (result != SDL_APP_CONTINUE) {
    return result;
  }

  SDL_GetTextureSize(image.texture, &image.dst.w, &image.dst.h);

  image.name = name;

  int index = next_index();
  images[index] = image;

  return SDL_APP_CONTINUE;
}

Image find_image(char *name) {
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (images[i].name == NULL) {

      continue;
    }

    if (images[i].name == name) {
      return images[i];
    }
  }
}

void image_close() {
  for (int i = 0; i < BUFFER_SIZE; i++) {
    if (images[i].texture != NULL) {
      SDL_DestroyTexture(images[i].texture);
    }

    /*if (images[i].name != NULL) {
      SDL_free(images[i].name);
    }*/
  }
}
