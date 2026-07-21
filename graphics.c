#include "graphics.h"
#include "config.h"
#include "snake.h"

#include <SDL3/SDL.h>

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Texture *texture = NULL;

uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

int initialize_sdl(void) {
  // Initializing SDL
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  window = SDL_CreateWindow("AI Snake", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
  if (window == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n",
                 SDL_GetError());
    return 1;
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (renderer == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create renderer: %s\n",
                 SDL_GetError());
    return 1;
  }

  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH,
                              WINDOW_HEIGHT);
  if (texture == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create texture: %s\n",
                 SDL_GetError());
    return 1;
  }

  return 0;
}

void rendering(uint32_t color) {
  for (int row = 0; row < WINDOW_HEIGHT; row++) {
    for (int column = 0; column < WINDOW_WIDTH; column++) {

      if (column % CELL_SIZE == 0 || row % CELL_SIZE == 0) {
        buffer[row * WINDOW_WIDTH + column] = 0x000000FF;
        continue;
      }

      buffer[row * WINDOW_WIDTH + column] = color;
    }
  }
}

void update_framebuffer(SDL_Renderer *rnd, SDL_Texture *ter) {
  SDL_UpdateTexture(
      ter, NULL, buffer,
      WINDOW_WIDTH *
          sizeof(uint32_t)); // Upload the pixel array INTO the texture

  SDL_RenderClear(rnd); // Clear last render(framebuffer)
  SDL_RenderTexture(rnd, ter, NULL,
                    NULL); // Render new texture(copy the texture)
  SDL_RenderPresent(
      rnd); // Show new render(swaping the old framebuffer with new one)
}

void cleanup(SDL_Window *win, SDL_Renderer *rnd, SDL_Texture *ter) {
  SDL_DestroyTexture(ter);
  SDL_DestroyRenderer(rnd);
  SDL_DestroyWindow(win);
  SDL_Quit();
}

void snake_rendering(const Snake *s) {
  for (int part = 0; part < s->length; part++) {

    int position = (s->body[part].y_pos * CELL_SIZE) * WINDOW_WIDTH +
                   (s->body[part].x_pos * CELL_SIZE);
    for (int i = 0; i < s->body[part].height; i++) {
      for (int j = 0; j < s->body[part].width; j++) {

        buffer[position + (i * WINDOW_WIDTH) + j] = s->body[part].color;
      }
    }
  }
}

void apple_rendering(const Apple *apple) {
  int position = (apple->y_pos * CELL_SIZE) * WINDOW_WIDTH +
                   (apple->x_pos * CELL_SIZE);

  for (int i = 0; i < apple->height; i++) {
    for (int j = 0; j < apple->width; j++) {

      buffer[position + (i * WINDOW_WIDTH) + j] = apple->color;
    }
  }
}
