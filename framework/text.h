typedef struct {
  char *name;
  SDL_Texture *texture;
  SDL_FRect dst;
} Text;

SDL_AppResult add_text(char *name, char *string);
SDL_AppResult update_text(char *name, char *string);
Text find_text(char *name);
void text_close();
