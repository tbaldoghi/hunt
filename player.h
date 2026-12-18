typedef struct {
  int positionX;
  int positionY;
} Player;

extern Player player;

void move_player(SDL_Event *event);
