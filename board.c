#define BOARD_SIZE 8

typedef struct {
  int x;
  int y;
} Tile;

Tile board[BOARD_SIZE][BOARD_SIZE];

void create_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      Tile tile;
      tile.x = i;
      tile.y = j;

      board[i][j] = tile;
    }
  }
}

void draw() {

}
