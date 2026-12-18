#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */

#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "framework/app_base.h"
#include "framework/font.h"
#include "framework/image.h"
#include "framework/graphics.h"
#include "board.h"
#include "player.h"

#define TITLE "Treasure Hunt"
#define DEFAULT_WINDOW_WIDTH 640
#define DEFAULT_WINDOW_HEIGHT 360
#define VIEWPORT_WIDTH 320
#define VIEWPORT_HEIGHT 180

static SDL_Texture *texture = NULL;
static SDL_Texture *character_texture = NULL;
SDL_Texture *text_border_texture = NULL;

SDL_Texture *textures[8][8];

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  SDL_Color color = { 255, 255, 255, SDL_ALPHA_OPAQUE };
  SDL_Surface *text = NULL;

  app_base_init(TITLE, DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT, VIEWPORT_WIDTH, VIEWPORT_HEIGHT);

  /* Create the text */
  text = TTF_RenderText_Solid(font, "Hello Font!", 0, color);

  if (text) {
      texture = SDL_CreateTextureFromSurface(renderer, text);
      SDL_DestroySurface(text);
  }

  if (!texture) {
      SDL_Log("Couldn't create text: %s\n", SDL_GetError());
      return SDL_APP_FAILURE;
  }

  add_image("character", "character.png");
  character_texture = find_image("character").texture;

  // load_texture(&character_texture, "character.png");

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      char *fileName;
      //SDL_Texture *texture = NULL;

      if (j % 2 == 0) {
        if (i % 2 == 0) {
          fileName = "tile_a.png";
        } else {
          fileName = "tile_b.png";
        }
      } else {
        if (i % 2 != 0) {
          fileName = "tile_a.png";
        } else {
          fileName = "tile_b.png";
        }
      }

      char imageName[10];

      snprintf(imageName, 10, "tile_%d_%d", i, j);
      add_image(imageName, fileName);

      //load_texture(&texture, fileName);

     // printf("find image, %s\n", find_image(imageName).name);
      //printf("find image, %d\n", find_image(imageName).texture);

      //textures[i][j] = texture;
      //printf("%s\n", fileName);
      //printf("%s\n", imageName);
      //printf("%s\n", find_image(imageName).name);
      // printf("%d\n", find_image(imageName).texture);
      textures[i][j] = find_image(imageName).texture;
    }
  }

  create_board();

  return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  if (event->type == SDL_EVENT_KEY_DOWN) {
    if (event->key.key == SDLK_ESCAPE) {
      return SDL_APP_SUCCESS;
    }
  }

  move_player(event);

  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
  }

  return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
  draw_begin(renderer);

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      SDL_FRect dst;
      char *fileName;

      SDL_GetTextureSize(textures[i][j], &dst.w, &dst.h);

      dst.x = dst.w * i + 72;
      dst.y = dst.h * j + 2;

      SDL_RenderTexture(renderer, textures[i][j], NULL, &dst);
    }
  }

  SDL_FRect character_dst;

  SDL_GetTextureSize(character_texture, &character_dst.w, &character_dst.h);

  character_dst.x = 22 * player.positionX + 73;
  character_dst.y = 22 * player.positionY + 3;

  SDL_RenderTexture(renderer, character_texture, NULL, &character_dst);

  draw_end(renderer);

  return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  font_close();
  image_close();
}
