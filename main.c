#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */

#include <stdio.h>
#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include "framework/app_base.h"
#include "framework/font.h"
#include "framework/image.h"
#include "framework/graphics.h"
#include "framework/util.h"
#include "framework/text.h"
#include "board.h"
#include "player.h"

#define TITLE "Treasure Hunt"
#define DEFAULT_WINDOW_WIDTH 640
#define DEFAULT_WINDOW_HEIGHT 360
#define VIEWPORT_WIDTH 320
#define VIEWPORT_HEIGHT 180

static SDL_Texture *texture = NULL;
Image character;
Text inventoryText;
Text castNetText;
Text stoneText;
Text antidoteText;
Text whipText;
SDL_Texture *text_border_texture = NULL;

SDL_Texture *textures[8][8];

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  app_base_init(TITLE, DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT, VIEWPORT_WIDTH, VIEWPORT_HEIGHT);

  add_image("character", "character.png");
  character = find_image("character");

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      char *fileName;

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

      char imageName[12];

      snprintf(imageName, 12, "tile_%d_%d", i, j);

      char *name = strcopy_safe(imageName);

      add_image(name, fileName);

      textures[i][j] = find_image(name).texture;

      //SDL_free(name);
    }
  }

  add_text("inventory_title", "Inventory");
  inventoryText = find_text("inventory_title");
  add_text("inventory_cast_net", "Cast net: 1");
  castNetText = find_text("inventory_cast_net");
  add_text("inventory_stone", "Stone: 2");
  stoneText = find_text("inventory_stone");
  printf("%d\n", stoneText.texture);
  add_text("inventory_antidote", "Antidote: 2");
  antidoteText = find_text("inventory_antidote");
  add_text("inventory_whip", "Whip: 1");
  whipText = find_text("inventory_whip");

  update_text("inventory_stone", "Something else");
  printf("%d\n", stoneText.texture);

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

  character.dst.x = ((int)character.dst.w + 2) * player.positionX + 73;
  character.dst.y = ((int)character.dst.h + 2) * player.positionY + 3;

  SDL_RenderTexture(renderer, character.texture, NULL, &character.dst);

  inventoryText.dst.x = 256;
  inventoryText.dst.y = 2;

  SDL_RenderTexture(renderer, inventoryText.texture, NULL, &inventoryText.dst);

  castNetText.dst.x = 256;
  castNetText.dst.y = 2 + 16;

  SDL_RenderTexture(renderer, castNetText.texture, NULL, &castNetText.dst);

  stoneText.dst.x = 256;
  stoneText.dst.y = 2 + (16 * 2);

  SDL_RenderTexture(renderer, stoneText.texture, NULL, &stoneText.dst);

  antidoteText.dst.x = 256;
  antidoteText.dst.y = 2 + (16 * 3);

  SDL_RenderTexture(renderer, antidoteText.texture, NULL, &antidoteText.dst);
  
  whipText.dst.x = 256;
  whipText.dst.y = 2 + (16 * 4);

  SDL_RenderTexture(renderer, whipText.texture, NULL, &whipText.dst);

  draw_end(renderer);

  return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  font_close();
  image_close();
  text_close();
}
