#include <SDL3/SDL_events.h>

typedef struct {
  int positionX;
  int positionY;
} Player;

Player player = { 0, 0 };

void move_player(SDL_Event *event) {
  if (event->type == SDL_EVENT_KEY_UP) {
    if (event->key.key == SDLK_W || event->key.key == SDLK_UP) {
      if (player.positionY > 0) {
        player.positionY--;
      }
    } else if (event->key.key == SDLK_A || event->key.key == SDLK_LEFT) {
      if (player.positionX > 0) {
        player.positionX--;
      }
    } else if (event->key.key == SDLK_S || event->key.key == SDLK_DOWN) {
      if (player.positionY < 8 - 1) {
        player.positionY++;
      }
    } else if (event->key.key == SDLK_D || event->key.key == SDLK_RIGHT) {
      if (player.positionX < 8 - 1) {
        player.positionX++;
      }
    }
  }
}
