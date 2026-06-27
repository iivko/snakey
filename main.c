#include <stdbool.h>
#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

#define SNAKE_WIDTH 10
#define SNAKE_HEIGHT 10

#define APPLE_SIZE 5

#define DELAY 16 // 16 ms because 1000 ms / 60 fps ≈ 16.67

uint32_t pixels[WINDOW_WIDTH * WINDOW_HEIGHT];

void rendering(uint32_t color) {
  for (int row = 0; row < WINDOW_HEIGHT; row++) {
    for (int column = 0; column < WINDOW_WIDTH; column++) {
      pixels[row * WINDOW_WIDTH + column] = color;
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

  bool run = true;
  while (run) {
    SDL_Delay(DELAY);
    SDL_Event event;

    // It will be good the rendering of the map happen before any input.
    rendering(0x00FF08FF);

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        run = false;
      }
    }

    SDL_UpdateTexture(texture, NULL, pixels, WINDOW_WIDTH * sizeof(uint32_t)); // Upload the pixel array INTO the texture

    SDL_RenderClear(renderer); // Clear last render(framebuffer)
    SDL_RenderTexture(renderer, texture, NULL, NULL); // Rrender new texture(copy the texture)
    SDL_RenderPresent(renderer); // Show new render(swaping the old framebuffer with new one)
  }

  // Clean up
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
