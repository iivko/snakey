#include <stdbool.h>
#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

#define WINDOW_SIZE (WINDOW_WIDTH * WINDOW_HEIGHT) // 960000 pixels

#define CELL_SIZE 20

#define SNAKE_COLOR 0xF01111FF
#define START_BODY_SIZE 3

#define MAP_GRID (WINDOW_SIZE / CELL_SIZE)
#define X_GRID (WINDOW_WIDTH / CELL_SIZE)  // 1200 / 20 = 60
#define Y_GRID (WINDOW_HEIGHT / CELL_SIZE) // 800 / 20 = 40

#define DELAY 16 // 16 ms because 1000 ms / 60 fps ≈ 16.67

uint32_t buffer[WINDOW_WIDTH * WINDOW_HEIGHT];

typedef struct {
  int width, height, x_pos, y_pos;
  uint32_t color;
} SnakeBody;

struct Snake {
  SnakeBody body[MAP_GRID - CELL_SIZE]; // Max body
  int length, score;
};

struct Apple {
  int width, height, x_pos, y_pos;
  uint32_t color;
};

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

int main(void) {

  // window and renderer object/struct
  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  SDL_Texture *texture = NULL;

  // Initializing SDL
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  window = SDL_CreateWindow("AI Snake", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
  if (window == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
    return 1;
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (renderer == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create renderer: %s\n", SDL_GetError());
    return 1;
  }

  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);
  if (texture == NULL) {
    SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create texture: %s\n", SDL_GetError());
    return 1;
  }

  bool run = true;
  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    // 0xF01111FF
    SnakeBody s = {
        .width = CELL_SIZE,
        .height = CELL_SIZE,
        .x_pos = 20,
        .y_pos = 15,
        .color = 0xF01111FF
    };

    int position = (s.y_pos * CELL_SIZE) * WINDOW_WIDTH + (s.x_pos * CELL_SIZE);
    for (int i = 0; i < s.height; i++) {
      for (int j = 0; j < s.width; j++) {

        buffer[position + (i * WINDOW_WIDTH) + j] = s.color;
      }
    }

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
      }
    }

    SDL_UpdateTexture(texture, NULL, buffer, WINDOW_WIDTH * sizeof(uint32_t)); // Upload the pixel array INTO the texture

    SDL_RenderClear(renderer); // Clear last render(framebuffer)
    SDL_RenderTexture(renderer, texture, NULL, NULL); // Render new texture(copy the texture)
    SDL_RenderPresent(renderer); // Show new render(swaping the old framebuffer with new one)
  }

  // Clean up
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
