typedef struct {
  char *name;
  int width;
  int height;
  SDL_Texture *texture;
} Image;

SDL_AppResult add_image(char *name, char *fileName);
SDL_AppResult load_texture(SDL_Texture **texture, char *image_path);
Image find_image(char *name);
void image_close();